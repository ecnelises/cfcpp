#include "ir/vm.hpp"
#include <algorithm>
#include <utility>

namespace cf::ir {
// Streams are VM objects. Their handles have guest provenance and the
// directory lives for exactly one VM. No path is interpreted by the host.
VM::Value VM::standard_stream(int id) {
  if (id < 0 || id > 2)
    ub("stream", "invalid standard stream number");
  auto &p = standard_streams[id];
  if (!p.bits) {
    p = alloc(8, Static, true, false);
    auto &s = streams[p.bits];
    s.standard = id;
    s.readable = id == 0;
    s.writable = id != 0;
  }
  return p;
}
VM::Stream &VM::stream(Value handle) {
  auto it = streams.find(handle.bits);
  if (it == streams.end() || (checked && handle.origin.owner != handle.bits))
    ub("stream", "invalid or closed stream");
  return it->second;
}
string &VM::contents(Stream &s) {
  switch (s.standard) {
  case 0:
    return input;
  case 1:
    return output;
  case 2:
    return errors;
  default:
    return *s.file;
  }
}
void VM::file_error(int number) {
  if (auto it = addresses.find("__cf_errno"); it != addresses.end())
    put(pointer(it->second), pack(number, 4), {});
}
void VM::drop_file(const std::shared_ptr<string> &file) {
  if (file && file.use_count() == 1)
    file_bytes -= file->size();
}
bool VM::stream_write(Stream &s, string_view bytes) {
  s.touched = true;
  if (!s.writable) {
    file_error(9);
    s.error = true;
    return false;
  }
  if (checked && s.reading && !s.eof)
    ub("stream-order",
       "output after input without positioning an update stream");
  s.writing = true;
  s.reading = false;
  auto &storage = contents(s);
  if (s.append)
    s.position = storage.size();
  if (bytes.empty())
    return true;
  if (s.position > memory_limit || bytes.size() > memory_limit - s.position)
    error("output limit exceeded", "E.vm.limit");
  size_t end = s.position + bytes.size();
  if (end > storage.size()) {
    size_t increase = end - storage.size();
    if (increase > memory_limit - used - file_bytes)
      error("stream storage limit exceeded", "E.vm.limit");
    file_bytes += increase;
    storage.resize(end);
  }
  storage.replace(s.position, bytes.size(), bytes);
  s.position = end;
  return true;
}
void VM::stream_read(Stream &s) {
  s.touched = true;
  if (!s.readable) {
    file_error(9);
    s.error = true;
    return;
  }
  if (checked && s.writing)
    ub("stream-order",
       "input after output without flushing or positioning an update stream");
  s.reading = true;
  s.writing = false;
}
int VM::stream_get(Stream &s) {
  stream_read(s);
  if (!s.readable || s.eof)
    return -1;
  if (s.pushed >= 0)
    return std::exchange(s.pushed, -1);
  auto &bytes = contents(s);
  if (s.position >= bytes.size()) {
    s.eof = true;
    s.reading = false;
    return -1;
  }
  return uint8_t(bytes[s.position++]);
}

VM::Value VM::via_list(const string &name, const vector<Value> &args) {
  if (args.empty())
    ub("format", "missing va_list");
  auto list = args.back();
  // Pointer va_list ABIs pass the cursor directly, the remaining ABIs
  // provide the address of the guest object holding it.
  auto position = sequences.contains(list.origin.owner) ? list : cursor(list);
  const auto &sequence = sequences.at(position.origin.owner);
  size_t offset = position.bits - position.origin.owner;
  if (offset % 8 || offset / 8 > sequence.actual->size() - sequence.first)
    ub("va-list", "invalid va_list position for formatted I/O");
  vector<Value> result(args.begin(), args.end() - 1);
  result.insert(result.end(),
                sequence.actual->begin() + sequence.first + offset / 8,
                sequence.actual->end());
  std::span<const string> names(*sequence.types);
  if (!names.empty())
    names = names.subspan(std::min(offset / 8, names.size()));
  return name.ends_with("scanf") ? scan(name, result, {names})
                                 : print(name, result, {names});
}

std::optional<VM::Value> VM::stream_call(const string &name,
                                         const vector<Value> &args,
                                         FormatTypes types) {
  auto count = args.size();
  if ((name == "__cf_std_stream" || name == "__acrt_iob_func") && count == 1)
    return standard_stream(int(args[0].bits));
  if (name == "printf" || name == "fprintf" || name == "sprintf" ||
      name == "snprintf")
    return print(name, args, types);
  if (name == "vprintf" || name == "vfprintf" || name == "vsprintf" ||
      name == "vsnprintf")
    return via_list(name.substr(1), args);
  if (name == "scanf" || name == "fscanf" || name == "sscanf")
    return scan(name, args, types);
  if (name == "vscanf" || name == "vfscanf" || name == "vsscanf")
    return via_list(name.substr(1), args);
  if (name == "__stdio_common_vfprintf" && count == 5)
    return via_list("fprintf", {args[1], args[2], args[4]});
  if (name == "__stdio_common_vsprintf" && count == 6)
    return via_list("snprintf", {args[1], args[2], args[3], args[5]});
  if (name == "__stdio_common_vfscanf" && count == 5)
    return via_list("fscanf", {args[1], args[2], args[4]});
  if (name == "__stdio_common_vsscanf" && count == 6)
    return via_list("sscanf", {args[1], args[3], args[5]});
  if (name == "getchar" && !count)
    return Value(stream_get(stream(standard_stream(0))));
  if (name == "putchar" && count == 1) {
    auto byte = uint8_t(args[0].bits);
    return Value(stream_write(stream(standard_stream(1)), string(1, char(byte)))
                     ? byte
                     : -1);
  }
  if (name == "puts" && count == 1)
    return Value(
        stream_write(stream(standard_stream(1)), cstring(args[0]) + "\n") ? 0
                                                                          : -1);
  if (name == "perror" && count == 1) {
    string text = args[0].bits ? cstring(args[0]) : "";
    if (!text.empty())
      text += ": ";
    int number = 0;
    if (auto it = addresses.find("__cf_errno"); it != addresses.end())
      number = int(unpack(pointer(it->second), 4));
    text += cstring(builtin("strerror", {Value(number)})) + "\n";
    stream_write(stream(standard_stream(2)), text);
    return Value(0);
  }
  if (name == "tmpnam" && count == 1) {
    string path;
    do {
      if (temporary_counter >= 238328)
        return Value(0);
      path = ".cf-tmp-" + to_string(temporary_counter++);
    } while (files.contains(path));
    auto dst = args[0];
    if (!dst.bits) {
      if (!temporary_name.bits)
        temporary_name = alloc(20, Static);
      dst = temporary_name;
    }
    put(dst, path + '\0', {});
    return dst;
  }
  if ((name == "remove" && count == 1) || (name == "rename" && count == 2)) {
    auto path = cstring(args[0]);
    auto it = files.find(path);
    if (it == files.end()) {
      file_error(2);
      return Value(-1);
    }
    if (count == 2) {
      auto target = cstring(args[1]);
      if (target == path)
        return Value(0);
      if (target.size() > memory_limit - used - file_bytes + path.size())
        error("file name limit exceeded", "E.vm.limit");
      if (auto old = files.find(target); old != files.end()) {
        drop_file(old->second);
        file_bytes -= target.size();
        files.erase(old);
      }
      auto node = files.extract(it);
      node.key() = target;
      files.insert(std::move(node));
      file_bytes += target.size();
    } else {
      drop_file(it->second);
      files.erase(it);
    }
    file_bytes -= path.size();
    return Value(0);
  }
  if ((name == "tmpfile" && !count) || (name == "fopen" && count == 2) ||
      (name == "freopen" && count == 3)) {
    Value handle;
    Stream fresh;
    if (count == 3) {
      handle = args[2];
      auto &old = stream(handle);
      if (!args[0].bits) {
        fresh.standard = old.standard;
        fresh.file = old.file;
      }
      drop_file(old.file);
      streams.erase(handle.bits);
    }
    auto failure = [&](int number) {
      if (handle.bits)
        release(handle.bits);
      file_error(number);
      return Value(0);
    };
    auto mode = count ? cstring(args[1]) : "w+b";
    if (mode.empty() || !string_view("rwa").contains(mode[0]))
      return failure(22);
    auto flags = string_view(mode).substr(1);
    bool exclusive = flags.ends_with('x');
    if (exclusive)
      flags.remove_suffix(1);
    if ((exclusive && mode[0] != 'w') ||
        (!flags.empty() && flags != "b" && flags != "+" && flags != "+b" &&
         flags != "b+"))
      return failure(22);
    fresh.readable = mode[0] == 'r' || flags.contains('+');
    fresh.writable = mode[0] != 'r' || flags.contains('+');
    fresh.append = mode[0] == 'a';
    if (!count)
      fresh.file = std::make_shared<string>();
    else if (args[0].bits) {
      auto path = cstring(args[0]);
      if (path.empty())
        return failure(2);
      auto it = files.find(path);
      if (it != files.end()) {
        if (exclusive)
          return failure(17);
        fresh.file = it->second;
      } else {
        if (mode[0] == 'r')
          return failure(2);
        if (files.size() >= 65536 ||
            path.size() > memory_limit - used - file_bytes)
          error("virtual directory limit exceeded", "E.vm.limit");
        file_bytes += path.size();
        fresh.file = std::make_shared<string>();
        files.emplace(std::move(path), fresh.file);
      }
    } else if (count != 3 || !fresh.file)
      return failure(22);
    if (mode[0] == 'w') {
      file_bytes -= fresh.file->size();
      fresh.file->clear();
    }
    if (fresh.append && !fresh.readable)
      fresh.position = fresh.file->size();
    if (!handle.bits)
      handle = alloc(8, Static, true, false);
    streams.emplace(handle.bits, std::move(fresh));
    return handle;
  }
  if (name == "fflush" && count == 1) {
    if (!args[0].bits) {
      for (auto &[_, file] : streams)
        file.writing = false;
    } else {
      auto &file = stream(args[0]);
      if (checked && (!file.writable || file.reading))
        ub("stream-order", "fflush on an input stream");
      file.touched = true;
      file.writing = false;
    }
    return Value(0);
  }
  if (count == 1) {
    if (name == "fclose") {
      auto &file = stream(args[0]);
      drop_file(file.file);
      streams.erase(args[0].bits);
      release(args[0].bits);
      return Value(0);
    }
    if (name == "getc" || name == "fgetc")
      return Value(stream_get(stream(args[0])));
    if (name == "feof" || name == "ferror" || name == "clearerr" ||
        name == "ftell" || name == "rewind") {
      auto &file = stream(args[0]);
      file.touched = true;
      if (name == "feof")
        return Value(file.eof);
      if (name == "ferror")
        return Value(file.error);
      if (name == "ftell")
        return Value(file.tell());
      if (name == "rewind") {
        file.position = 0;
        file.pushed = -1;
        file.reading = file.writing = false;
      }
      file.error = file.eof = false;
      return Value(0);
    }
  }
  if ((name == "setbuf" && count == 2) || (name == "setvbuf" && count == 4)) {
    auto &file = stream(args[0]);
    if (checked && file.touched)
      ub("stream-order", "buffering must be set before using the stream");
    // The virtual device transfers bytes immediately. A supplied buffer
    // remains owned by the caller.
    bool windows = mod.target.os == Target::Windows;
    int mode = count == 4 ? int(args[2].bits) : 0;
    if (mode && mode != (windows ? 64 : 1) && mode != (windows ? 4 : 2))
      return Value(-1);
    if (args[1].bits && count == 4 && args[3].bits && mode != (windows ? 4 : 2))
      resolve(args[1], args[3].bits, true);
    return Value(0);
  }
  if (count == 2 && (name == "fputc" || name == "putc" || name == "fputs" ||
                     name == "ungetc")) {
    auto &file = stream(args[1]);
    int byte = uint8_t(args[0].bits);
    if (name == "ungetc") {
      if (int(args[0].bits) == -1 || file.pushed >= 0 || !file.readable)
        return Value(-1);
      stream_read(file);
      file.pushed = byte;
      file.eof = false;
      return Value(byte);
    }
    if (name == "fputs")
      return Value(stream_write(file, cstring(args[0])) ? 0 : -1);
    return Value(stream_write(file, string(1, char(byte))) ? byte : -1);
  }
  if (name == "fgets" && count == 3) {
    auto &file = stream(args[2]);
    int max = int(args[1].bits);
    if (max < 1)
      return Value(0);
    string line;
    while (line.size() < size_t(max - 1)) {
      int byte = stream_get(file);
      if (byte < 0) {
        if (line.empty() || file.error)
          return Value(0);
        break;
      }
      line += char(byte);
      if (byte == '\n')
        break;
    }
    put(args[0], line + '\0', {});
    return args[0];
  }
  if ((name == "fread" || name == "fwrite") && count == 4) {
    auto &file = stream(args[3]);
    auto size = args[1].bits, items = args[2].bits;
    if (!size || !items)
      return Value(0);
    if (items > UINT64_MAX / size)
      ub("bounds", "object sequence too large for stream transfer");
    auto length = size * items;
    if (name == "fwrite")
      return Value(stream_write(file, read_bytes(args[0], length)) ? items : 0);
    stream_read(file);
    if (!file.readable || file.eof)
      return Value(0);
    string bytes;
    if (file.pushed >= 0)
      bytes += char(stream_get(file));
    auto &data = contents(file);
    if (file.position < data.size()) {
      auto n = std::min(length - bytes.size(), data.size() - file.position);
      bytes.append(data, file.position, n);
      file.position += n;
    }
    if (bytes.size() != length) {
      file.eof = true;
      file.reading = false;
    }
    if (!bytes.empty())
      put(args[0], bytes, {});
    return Value(bytes.size() / size);
  }
  if ((count == 2 && (name == "fgetpos" || name == "fsetpos")) ||
      (count == 3 && name == "fseek")) {
    auto &file = stream(args[0]);
    file.touched = true;
    int64_t position;
    if (count == 2) {
      size_t width = mod.target.os == Target::Linux ? 16 : 8;
      resolve(args[1], width, name == "fgetpos", 8);
      if (name == "fgetpos") {
        auto bytes = pack(file.tell(), 8);
        bytes.resize(width);
        put(args[1], bytes, {});
        return Value(0);
      }
      position = int64_t(unpack(args[1], 8));
    } else {
      int whence = int(args[2].bits);
      int64_t offset = mod.target.long_size() == 4 ? int32_t(args[1].bits)
                                                   : int64_t(args[1].bits);
      int64_t start = whence == 2   ? contents(file).size()
                      : whence == 1 ? file.tell()
                                    : 0;
      if (whence < 0 || whence > 2 || offset > INT64_MAX - start) {
        file_error(22);
        return Value(-1);
      }
      position = start + offset;
    }
    if (position < 0) {
      file_error(22);
      return Value(-1);
    }
    file.position = position;
    file.pushed = -1;
    file.eof = file.reading = file.writing = false;
    return Value(0);
  }
  return std::nullopt;
}
} // namespace cf::ir
