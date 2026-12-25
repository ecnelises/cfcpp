constexpr int increment(int x) { return x + 1; }
constexpr int sum(int n) {
  if (n == 0)
    return 0;
  return n + sum(n - 1);
}

struct Total {
  int value;
  constexpr Total(int n) : value(n) {}
};

constexpr Total answer{increment(sum(8)) + 5};
static_assert(answer.value == 42);
static_assert(sum(2) == 3);

int main() { return answer.value; }
