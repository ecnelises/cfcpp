extern int state;
struct V {
  ~V() noexcept(false);
};
struct D : virtual V {
  ~D() noexcept(false);
};
D::~D() noexcept(false) try {
} catch (int n) {
  throw 9;
}
