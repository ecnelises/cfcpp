#include <__cf/rb_tree>
#include <cstdio>

namespace {
using Link = std::__cf::TreeLink;
using Root = std::__cf::TreeRoot;

struct Node : Link {
  int key;
};
int key(Link *p) { return static_cast<Node *>(p)->key; }

// Independently enumerate permutations in lexicographic order.
bool advance_order(int *a, int n) {
  int i = n - 2;
  while (i >= 0 && a[i] > a[i + 1])
    --i;
  if (i < 0)
    return false;
  int j = n - 1;
  while (a[j] < a[i])
    --j;
  int t = a[i];
  a[i] = a[j];
  a[j] = t;
  for (int k = i + 1, r = n - 1; k < r; ++k, --r) {
    t = a[k];
    a[k] = a[r];
    a[r] = t;
  }
  return true;
}

struct Model {
  Root tree;
  Node nodes[64];
  bool present[64]{};
  int live = 0;
  int visited = 0;
  int black_height(Link *p, Link *parent, int lo, int hi) {
    if (!p)
      return 1;
    if (p->parent != parent || p->header || (parent->red && p->red))
      return -1;
    int k = key(p);
    if (k <= lo || k >= hi || !present[k] || &nodes[k] != p || ++visited > live)
      return -1;
    int left = black_height(p->left, p, lo, k);
    int right = black_height(p->right, p, k, hi);
    if (left < 0 || left != right)
      return -1;
    return left + (p->red ? 0 : 1);
  }
  bool valid() {
    Link *root = tree.header.parent;
    if (tree.count != static_cast<std::size_t>(live) || !tree.header.header ||
        tree.header.red)
      return false;
    if (!live)
      return !root && tree.header.left == tree.end() &&
             tree.header.right == tree.end();
    if (!root || root->red)
      return false;
    visited = 0;
    if (black_height(root, tree.end(), -1, 64) < 0 || visited != live)
      return false;
    Link *p = tree.header.left;
    Link *previous = nullptr;
    for (int i = 0; i < live; ++i) {
      if (!p || p == tree.end())
        return false;
      if (previous && (p->previous() != previous || key(previous) >= key(p)))
        return false;
      previous = p;
      p = p->next();
    }
    return p == tree.end() && previous == tree.header.right &&
           tree.end()->previous() == previous;
  }
  bool toggle(int k) {
    Node *n = &nodes[k];
    if (present[k]) {
      if (tree.detach(n) != n || n->left || n->right || n->parent)
        return false;
      --live;
    } else {
      n->key = k;
      auto parent = tree.end();
      auto it = tree.header.parent;
      bool left = false;
      while (it) {
        parent = it;
        left = k < key(it);
        it = left ? it->left : it->right;
      }
      tree.attach({parent, left}, n);
      ++live;
    }
    present[k] = !present[k];
    return valid();
  }
};

int exhaustive() {
  int additions[] = {0, 1, 2, 3, 4};
  int orderings = 0;
  Model model;
  do {
    int removals[] = {0, 1, 2, 3, 4};
    do {
      for (int k : additions)
        if (!model.toggle(k))
          return -1;
      for (int k : removals)
        if (!model.toggle(k))
          return -1;
      ++orderings;
    } while (advance_order(removals, 5));
  } while (advance_order(additions, 5));
  return orderings;
}
bool random_edits() {
  Model model;
  unsigned s = 5050;
  for (int i = 0; i < 65536; ++i) {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    if (!model.toggle(static_cast<int>(s % 64)))
      return false;
    if (i % 79 == 0) {
      Root tmp;
      tmp.swap_nodes(model.tree);
      if (model.tree.count || model.tree.header.parent)
        return false;
      tmp.swap_nodes(model.tree);
      if (!model.valid())
        return false;
    }
  }
  return true;
}
} // namespace
int main() {
  if (exhaustive() != 14400)
    return 1;
  if (!random_edits())
    return 2;
  std::puts("14400 order pairs and 65536 red-black edits");
}
