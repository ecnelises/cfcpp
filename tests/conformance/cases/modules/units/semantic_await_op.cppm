export module semantic_await_op;
export struct Value {
  int number;
  int operator co_await() const { return number + 1; }
  operator int() const { return number; }
};
