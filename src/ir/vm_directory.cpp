#include "ir/vm.hpp"
#include <algorithm>

namespace cf::ir {
// The LP64 guest uses the Linux x86-64 layout for stat, statvfs and
// dirent. Encode fields individually, independent of the host libc.
std::optional<VM::Value> VM::file_call(const string &name,
                                       const vector<Value> &args) {
  size_t count = args.size();
  auto path = [&](size_t index = 0, bool follow = true, bool missing = false) {
    return file_path(cstring(args[index]), follow, missing);
  };
  // Operations on names must never follow a trailing directory symlink
  // and accidentally remove or replace the directory it refers to.
  auto entry = [&](size_t index, bool missing) {
    auto raw = cstring(args[index]);
    auto last = raw.find_last_not_of('/');
    if (last == string::npos)
      return file_path(raw, false, missing);
    bool trailing = last + 1 < raw.size();
    raw.resize(last + 1);
    auto leaf = string_view(raw).substr(raw.rfind('/') + 1);
    if (leaf == "." || leaf == "..")
      throw FileError{FileError::Invalid};
    auto full = file_path(raw, false, missing);
    if (trailing) {
      auto it = files.find(full);
      if (it == files.end()) {
        if (name != "rename")
          throw FileError{FileError::Missing};
      } else if (it->second->kind() != File::Directory)
        throw FileError{FileError::NotDirectory};
    }
    return full;
  };
  auto store_text = [&](Value dest, const string &text) {
    if (!dest.bits)
      dest = alloc(text.size() + 1, Heap);
    put(dest, text + '\0', {});
    return dest;
  };
  try {
    if (count == 1 && name == "remove") {
      remove_file(entry(0, false));
      return 0;
    }
    if (count == 2 && name == "rename") {
      auto from = entry(0, false);
      auto to = entry(1, true);
      if (files.at(from)->kind() != File::Directory &&
          cstring(args[1]).ends_with('/'))
        throw FileError{FileError::NotDirectory};
      rename_file(from, to);
      return 0;
    }
    if (count == 2 && name == "mkdir") {
      auto raw = cstring(args[0]);
      while (raw.size() > 1 && raw.back() == '/')
        raw.pop_back();
      create_file(file_path(raw, false, true),
                  File::Directory | (args[1].bits & 07777 & ~0022));
      return 0;
    }
    if (count == 2 && name == "link") {
      auto source = files.at(path(0, false));
      if (source->kind() == File::Directory)
        throw FileError{FileError::NotPermitted};
      auto dest = entry(1, true);
      if (files.contains(dest))
        throw FileError{FileError::Exists};
      if (files.size() >= 65536)
        error("virtual directory limit exceeded", "E.vm.limit");
      file_space(dest.size());
      writable_parent(dest).modified = file_time();
      files.emplace(dest, source);
      file_bytes += dest.size();
      ++source->links;
      return 0;
    }
    if (count == 2 && name == "symlink") {
      auto link = cstring(args[0]);
      if (link.empty())
        throw FileError{FileError::Missing};
      if (link.size() >= 4096)
        throw FileError{FileError::NameTooLong};
      create_file(entry(1, true), File::Link | 0777, std::move(link));
      return 0;
    }
    if (count == 3 && name == "readlink") {
      auto &link = *files.at(path(0, false));
      if (link.kind() != File::Link || !args[2].bits)
        throw FileError{FileError::Invalid};
      auto bytes = string_view(link.data).substr(0, args[2].bits);
      put(args[1], bytes, {});
      return bytes.size();
    }
    if (count == 2 && name == "realpath")
      return store_text(args[1], path());
    if (count == 2 && name == "getcwd") {
      if (args[1].bits <= working_directory.size() &&
          (args[0].bits || args[1].bits))
        throw FileError{FileError::Range};
      return store_text(args[0], working_directory);
    }
    if (count == 1 && (name == "chdir" || name == "opendir")) {
      auto dir = path();
      auto &node = *files.at(dir);
      if (node.kind() != File::Directory)
        throw FileError{FileError::NotDirectory};
      if (!(node.mode & (name == "chdir" ? 0100 : 0400)))
        throw FileError{FileError::Denied};
      if (name == "chdir") {
        working_directory = dir;
        return 0;
      }
      auto handle = alloc(8, Static, true, false);
      directories.emplace(handle.bits,
                          Directory{dir, {}, node.inode, alloc(280, Static)});
      return handle;
    }
    if (count == 1 && (name == "readdir" || name == "closedir")) {
      auto handle = args[0];
      auto it = directories.find(handle.bits);
      if (it == directories.end() ||
          (checked && handle.origin.owner != handle.bits))
        ub("directory", "invalid or closed directory handle");
      auto &dir = it->second;
      if (name == "closedir") {
        release(dir.entry.bits);
        release(handle.bits);
        directories.erase(it);
        return 0;
      }
      auto parent = files.find(dir.path);
      if (parent == files.end() || parent->second->inode != dir.inode)
        return 0;
      auto prefix = dir.path == "/" ? "/" : dir.path + '/';
      auto next = files.upper_bound(prefix + dir.previous);
      while (next != files.end() && next->first.starts_with(prefix)) {
        auto component = string_view(next->first).substr(prefix.size());
        if (auto slash = component.find('/'); slash != string_view::npos) {
          // Skip descendants without skipping a sibling whose name
          // starts with the same bytes as this component.
          next = files.lower_bound(prefix + string(component.substr(0, slash)) +
                                   '0');
          continue;
        }
        dir.previous = component;
        string record(280, '\0');
        record.replace(0, 8, pack(next->second->inode, 8));
        record.replace(16, 2, pack(280, 2));
        record[18] = char(next->second->mode >> 12);
        record.replace(19, component.size(), component);
        put(dir.entry, record, {});
        return dir.entry;
      }
      return 0;
    }
    if (count == 2 && (name == "stat" || name == "lstat")) {
      const auto &node = *files.at(path(0, name == "stat"));
      auto seconds = node.modified / 1000000000;
      auto nanos = node.modified % 1000000000;
      if (nanos < 0) {
        --seconds;
        nanos += 1000000000;
      }
      string data(144, '\0');
      data.replace(0, 8, pack(1, 8));
      data.replace(8, 8, pack(node.inode, 8));
      data.replace(16, 8, pack(node.links, 8));
      data.replace(24, 4, pack(node.mode, 4));
      data.replace(48, 8, pack(node.data.size(), 8));
      data.replace(88, 8, pack(seconds, 8));
      data.replace(96, 8, pack(nanos, 8));
      put(args[1], data, {});
      return 0;
    }
    if (count == 2 && name == "statvfs") {
      path();
      auto available = memory_limit - used - file_bytes;
      string data(112, '\0');
      data.replace(0, 8, pack(1, 8));
      data.replace(8, 8, pack(1, 8));
      data.replace(16, 8, pack(memory_limit, 8));
      data.replace(24, 8, pack(available, 8));
      data.replace(32, 8, pack(available, 8));
      put(args[1], data, {});
      return 0;
    }
    if (count == 2 && name == "truncate") {
      auto &file = *files.at(path());
      if (file.kind() == File::Directory)
        throw FileError{FileError::IsDirectory};
      if (!(file.mode & 0200))
        throw FileError{FileError::Denied};
      size_t bytes = args[1].bits;
      if (int64_t(bytes) < 0)
        throw FileError{FileError::Invalid};
      auto old = file.data.size();
      if (bytes > old)
        file_space(bytes - old);
      file.data.resize(bytes);
      if (old > 4096 && bytes < old / 2)
        file.data.shrink_to_fit();
      file_bytes = file_bytes - old + bytes;
      file.modified = file_time();
      return 0;
    }
    if (count == 2 && name == "chmod") {
      auto &file = *files.at(path());
      file.mode = file.kind() | (args[1].bits & 07777);
      return 0;
    }
    if (count == 4 && (name == "fchmodat" || name == "utimensat")) {
      auto flags = uint32_t(args[3].bits);
      if (flags & ~0x100u)
        throw FileError{FileError::Invalid};
      if (int32_t(args[0].bits) != -100)
        throw FileError{FileError::BadDescriptor};
      auto &file = *files.at(path(1, !flags));
      if (name == "fchmodat") {
        if (file.kind() == File::Link)
          throw FileError{FileError::Unsupported};
        file.mode = file.kind() | (args[2].bits & 07777);
      } else if (!args[2].bits)
        file.modified = file_time();
      else {
        auto p = args[2];
        p.bits += 16;
        auto seconds = unpack(p, 8);
        p.bits += 8;
        auto nanos = unpack(p, 8);
        if (nanos == 1073741823)
          file.modified = file_time();
        else if (nanos != 1073741822) {
          if (nanos >= 1000000000)
            throw FileError{FileError::Invalid};
          file.modified = int64_t(seconds * 1000000000 + nanos);
        }
      }
      return 0;
    }
    return {};
  } catch (const FileError &e) {
    file_error(e.number);
    if (name == "realpath" || name == "getcwd" || name == "opendir")
      return 0;
    return Value(-1);
  }
}
} // namespace cf::ir
