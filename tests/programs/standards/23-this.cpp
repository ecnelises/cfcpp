struct Pair {
  int x, y;
  constexpr int sum(this const auto &self) { return self.x + self.y; }
};
int main() { return Pair{40, 2}.sum(); }
