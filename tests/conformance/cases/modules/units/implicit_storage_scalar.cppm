export module implicit_storage_scalar;
export struct B {
  virtual ~B() = default;
  virtual int run() const { return 42; }
};
