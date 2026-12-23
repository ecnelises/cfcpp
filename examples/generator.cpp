#include <generator>
#include <print>
#include <ranges>

struct Node {
  int value;
  const Node *left = nullptr;
  const Node *right = nullptr;
};

std::generator<int> inorder(const Node *node) {
  if (node) {
    co_yield std::ranges::elements_of(inorder(node->left));
    co_yield node->value;
    co_yield std::ranges::elements_of(inorder(node->right));
  }
}

int main() {
  Node a{7}, b{23}, c{11}, branch{19, &c, &b}, root{9, &a, &branch};
  for (int value : inorder(&root) | std::views::take(4))
    std::println("{}", value);
}
