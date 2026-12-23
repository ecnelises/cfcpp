#include <__cf/hash_chain>
#include <cstdio>

namespace {
using Link = std::__cf::HashLink;
using Bucket = std::__cf::HashBucket;
using Root = std::__cf::HashRoot;
struct Node : Link {
  int key = -1;
  int sequence = 0;
};
constexpr int slots = 96, keys = 19, stride = 67;
Node nodes[slots];
Bucket scratch[2][stride];
bool present[slots];
Root table;
unsigned seed = 4861;
int sample(int n) {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return int(seed % unsigned(n));
}

Node *node(Link *p) { return static_cast<Node *>(p); }
std::size_t code(int k) { return unsigned(k) % 7; }
Link *lookup(int key) {
  auto b = table.bucket(code(key) % table.width);
  for (auto p = b.first; p; p = p->next) {
    if (node(p)->key == key)
      return p;
    if (p == b.last)
      break;
  }
  return nullptr;
}
bool verify() {
  bool seen[slots]{};
  int first[keys], last[keys];
  for (int i = 0; i < keys; ++i)
    first[i] = last[i] = -1;
  Link *starts[stride]{}, *ends[stride]{}, *prev = nullptr;
  std::size_t count = 0;
  for (auto p = table.first; p; p = p->next) {
    int i = int(node(p) - nodes);
    if (i < 0 || i >= slots || seen[i] || !present[i] || p->prev != prev)
      return false;
    seen[i] = true;
    ++count;
    int k = node(p)->key;
    if (p->code != code(k))
      return false;
    auto b = code(k) % table.width;
    if (starts[b] && ends[b] != prev)
      return false;
    if (!starts[b])
      starts[b] = p;
    ends[b] = p;
    if (first[k] < 0) {
      first[k] = i;
      if (!p->head)
        return false;
    } else if (p->head || prev != &nodes[last[k]] ||
               node(prev)->sequence >= node(p)->sequence)
      return false;
    last[k] = i;
    prev = p;
  }
  if (prev != table.last || count != table.count)
    return false;
  for (std::size_t i = 0; i < table.width; ++i) {
    auto &b = table.bucket(i);
    if (b.first != starts[i] || b.last != ends[i])
      return false;
  }
  for (int i = 0; i < slots; ++i) {
    if (present[i] != seen[i])
      return false;
    auto &n = nodes[i];
    if (!present[i]) {
      if (n.next || n.prev || n.peer)
        return false;
      continue;
    }
    int k = n.key;
    Link *other = nullptr;
    if (first[k] != last[k]) {
      if (i == first[k])
        other = &nodes[last[k]];
      if (i == last[k])
        other = &nodes[first[k]];
    }
    if (other != n.peer)
      return false;
  }
  return true;
}
} // namespace
int main() {
  int storage = 0;
  for (int i = 1; i <= 65536; ++i) {
    if (sample(8) == 0) {
      storage = 1 - storage;
      auto n = sample(stride) + 1;
      for (int j = 0; j < n; ++j)
        scratch[storage][j] = Bucket{};
      table.rebuild(n == 1 ? nullptr : scratch[storage], n);
    } else {
      int index = sample(slots);
      auto p = &nodes[index];
      if (present[index])
        table.detach(p);
      else {
        p->key = sample(keys);
        p->sequence = i;
        table.attach(p, code(p->key), lookup(p->key));
      }
      present[index] = !present[index];
    }
    if (!verify())
      return 1;
  }
  std::puts("65536 hash chain edits");
}
