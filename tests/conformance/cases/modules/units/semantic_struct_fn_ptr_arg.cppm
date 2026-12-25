export module semantic_struct_fn_ptr_arg;

export int pick(int x) { return x + 10; }
export double pick(double x) { return x + 1.0; }
export int twice(int x) { return x * 2; }
export constexpr int base_val = 2;

export struct Entry {
  int (*fn)(int);
  const int *data;
};

export struct Dispatch {
  int (*over)(int);
  int (*table[2])(int);
  Entry inner;
  int (*none)(int);
};

export template <Dispatch D> struct Holder {
  int tag = 1;
};

export using Picked = Holder<Dispatch{
    &pick, {&pick, &twice}, Entry{&twice, &base_val}, nullptr}>;
export using NullOnly = Holder<Dispatch{nullptr, {nullptr, nullptr}, Entry{nullptr, nullptr}, nullptr}>;
