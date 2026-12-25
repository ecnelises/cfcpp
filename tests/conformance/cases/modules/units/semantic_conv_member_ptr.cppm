export module semantic_conv_member_ptr;

export struct Counter {
  int value;
  int step;
  explicit operator bool() const;
  operator int() const;
  int add(int d) const;
};

Counter::operator bool() const { return value != 0; }
Counter::operator int() const { return value; }
int Counter::add(int d) const { return value + d; }

export struct ExplicitOnly {
  int v;
  explicit operator bool() const;
};
ExplicitOnly::operator bool() const { return v != 0; }

export using FieldPtr = int Counter::*;
export using MethodPtr = int (Counter::*)(int) const;

export constexpr FieldPtr null_field = nullptr;

export FieldPtr select_field(bool first) {
  return first ? &Counter::value : &Counter::step;
}
export MethodPtr get_adder() { return &Counter::add; }
export int read_field(const Counter &c, FieldPtr p) { return c.*p; }
