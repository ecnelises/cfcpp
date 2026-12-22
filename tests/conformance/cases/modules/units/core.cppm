export module calc:core;
export struct Operand {
  int value;
};
export constexpr int bias = 40;
export int compute(Operand v) { return v.value + bias; }
