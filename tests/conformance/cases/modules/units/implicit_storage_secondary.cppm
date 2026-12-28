export module implicit_storage_secondary;
export struct A {
  virtual int run() const { return 0; }
};
export struct B {
  virtual ~B() = default;
  virtual int run() const = 0;
};
export struct D : A, B {
  int run() const override;
};
int D::run() const { return 42; }
