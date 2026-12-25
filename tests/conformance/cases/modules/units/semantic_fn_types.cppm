export module semantic_fn_types;

export using BinOp = int(int, int);
export using NoThrowOp = int(int) noexcept;
export using VarFnPtr = int (*)(int, ...);

export struct Dispatch {
  int (*fn)(int);
};

export constexpr int (*null_cb)(int) = nullptr;

int inc(int x) { return x + 2; }
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

export int apply(int (*f)(int), int x) { return f ? f(x) : x; }
export BinOp *select_op(bool plus) { return plus ? &add : &sub; }
export Dispatch make_dispatch() { return {&inc}; }
export int run_dispatch(Dispatch d, int x) { return d.fn ? d.fn(x) : 0; }
export bool is_null_var(VarFnPtr p) { return p == nullptr; }
export bool is_same_nothrow(NoThrowOp *p) { return p == nullptr; }
