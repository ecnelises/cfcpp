#include "ir/vm.hpp"
#include <algorithm>

namespace cf::ir {
int64_t VM::file_time() const {
  auto now = services.clock(GuestServices::Clock::Realtime, false);
  if (!now)
    error("cannot get virtual file time", "E.vm.clock");
  return int64_t(uint64_t(now->seconds) * 1000000000 + now->nanoseconds +
                 time_offset);
}
void VM::file_space(size_t increase) const {
  if (used + file_bytes > memory_limit ||
      increase > memory_limit - used - file_bytes)
    error("virtual filesystem storage limit exceeded", "E.vm.limit");
}
void VM::init_files() {
  if (files.empty()) {
    create_file("/", File::Directory | 0755);
    create_file("/tmp", File::Directory | 01777);
  }
}
VM::File &VM::writable_parent(const string &path) {
  auto parent = path.substr(0, std::max<size_t>(1, path.rfind('/')));
  auto &node = *files.at(parent);
  if (!(node.mode & 0200))
    throw FileError{FileError::Denied};
  return node;
}

// Walk components inside the guest namespace. In particular, resolve a
// link before interpreting a following "..". No name reaches the host.
string VM::file_path(string path, bool follow, bool missing) {
  init_files();
  if (path.empty())
    throw FileError{FileError::Missing};
  if (path.size() >= 4096)
    throw FileError{FileError::NameTooLong};
  string result = path.front() == '/' ? "/" : working_directory;
  unsigned links = 0;
  size_t pos = 0;
  while (pos < path.size()) {
    while (pos < path.size() && path[pos] == '/')
      ++pos;
    if (pos == path.size())
      break;
    auto parent = files.find(result);
    if (parent == files.end())
      throw FileError{FileError::Missing};
    if (parent->second->kind() != File::Directory)
      throw FileError{FileError::NotDirectory};
    if (!(parent->second->mode & 0100))
      throw FileError{FileError::Denied};
    auto start = pos;
    while (pos < path.size() && path[pos] != '/')
      ++pos;
    auto name = string_view(path).substr(start, pos - start);
    if (name.size() > 255)
      throw FileError{FileError::NameTooLong};
    if (name == ".")
      continue;
    if (name == "..") {
      result.resize(std::max<size_t>(1, result.rfind('/')));
      continue;
    }
    auto base = result.size();
    if (base != 1)
      result += '/';
    result += name;
    if (result.size() >= 4096)
      throw FileError{FileError::NameTooLong};
    auto it = files.find(result);
    if (it == files.end()) {
      if (missing && path.find_first_not_of('/', pos) == string::npos)
        return result;
      throw FileError{FileError::Missing};
    }
    const auto &node = *it->second;
    if (node.kind() == File::Link && (follow || pos < path.size())) {
      if (++links > 40)
        throw FileError{FileError::Loop};
      if (node.data.empty())
        throw FileError{FileError::Missing};
      if (node.data.size() + path.size() - pos >= 4096)
        throw FileError{FileError::NameTooLong};
      result.resize(node.data.front() == '/' ? 1 : base);
      path = node.data + path.substr(pos);
      pos = 0;
    } else if (pos < path.size() && node.kind() != File::Directory)
      throw FileError{FileError::NotDirectory};
  }
  return result;
}
VM::FilePtr VM::create_file(const string &path, unsigned mode, string data) {
  if (files.contains(path))
    throw FileError{FileError::Exists};
  if (files.size() >= 65536)
    error("virtual directory limit exceeded", "E.vm.limit");
  file_space(path.size() + data.size());
  auto node = std::make_shared<File>();
  node->mode = mode;
  node->inode = next_inode++;
  node->links = node->kind() == File::Directory ? 2 : 1;
  node->modified = file_time();
  if (path != "/") {
    auto &parent = writable_parent(path);
    if (node->kind() == File::Directory)
      ++parent.links;
    parent.modified = node->modified;
  }
  file_bytes += path.size() + data.size();
  node->data = std::move(data);
  files.emplace(path, node);
  return node;
}
VM::FilePtr VM::open_file(string path, bool create, bool exclusive, bool read,
                          bool write) {
  auto full = file_path(path, !exclusive, create);
  auto it = files.find(full);
  if (it == files.end()) {
    if (!create)
      throw FileError{FileError::Missing};
    if (path.back() == '/')
      throw FileError{FileError::IsDirectory};
    return create_file(full, File::Regular | 0644);
  }
  if (exclusive)
    throw FileError{FileError::Exists};
  auto &file = *it->second;
  if (file.kind() == File::Directory)
    throw FileError{FileError::IsDirectory};
  if ((read && !(file.mode & 0400)) || (write && !(file.mode & 0200)))
    throw FileError{FileError::Denied};
  return it->second;
}
void VM::remove_file(const string &path) {
  if (path == "/" || path == working_directory)
    throw FileError{FileError::Busy};
  auto it = files.find(path);
  if (it == files.end())
    throw FileError{FileError::Missing};
  auto &parent = writable_parent(path);
  if (it->second->kind() == File::Directory) {
    auto prefix = path + '/';
    auto child = files.lower_bound(prefix);
    if (child != files.end() && child->first.starts_with(prefix))
      throw FileError{FileError::NotEmpty};
    --parent.links;
  }
  parent.modified = file_time();
  --it->second->links;
  drop_file(it->second);
  file_bytes -= path.size();
  files.erase(it);
}
void VM::rename_file(const string &from, const string &to) {
  if (from == to)
    return;
  if (from == "/" || to == "/")
    throw FileError{FileError::Busy};
  auto prefix = from + "/";
  if (to.starts_with(prefix))
    throw FileError{FileError::Invalid};
  auto it = files.find(from);
  if (it == files.end())
    throw FileError{FileError::Missing};
  auto &source = writable_parent(from);
  auto &destination = writable_parent(to);
  if (auto other = files.find(to); other != files.end()) {
    if (it->second == other->second)
      return;
    if (it->second->kind() == File::Directory) {
      if (other->second->kind() != File::Directory)
        throw FileError{FileError::NotDirectory};
    } else if (other->second->kind() == File::Directory)
      throw FileError{FileError::IsDirectory};
    remove_file(to);
  }
  // Move all keys together. A lexicographically adjacent directory can
  // appear before or after this subtree, so first collect the old keys.
  vector<string> names{from};
  for (auto child = files.lower_bound(prefix);
       child != files.end() && child->first.starts_with(prefix); ++child)
    names.push_back(child->first);
  if (to.size() > from.size())
    file_space((to.size() - from.size()) * names.size());
  if (it->second->kind() == File::Directory) {
    --source.links;
    ++destination.links;
  }
  source.modified = destination.modified = file_time();
  auto update = [&](string &path) {
    if (path == from || path.starts_with(prefix))
      path.replace(0, from.size(), to);
  };
  for (auto &name : names) {
    auto entry = files.extract(name);
    update(entry.key());
    files.insert(std::move(entry));
  }
  file_bytes -= from.size() * names.size();
  file_bytes += to.size() * names.size();
  update(working_directory);
  for (auto &[_, dir] : directories)
    update(dir.path);
}
} // namespace cf::ir
