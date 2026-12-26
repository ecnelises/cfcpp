export module semantic_locals;

export template <class T> struct Counter {
  T v = 0;
  constexpr Counter bump_and_prev(T delta) {
    Counter prev = *this;
    Counter &self = *this;
    self.v += delta;
    const Counter *cp = this;
    const Counter &cr = *cp;
    auto &ar = self.v;
    ar += 1;
    return prev.v + cr.v - self.v >= 0 ? prev : prev;
  }
  constexpr T read_via_refs() const {
    const T &vr = v;
    const T *vp = &v;
    const auto &ar = vr;
    return ar + *vp;
  }
};

export template <class T> constexpr T mutate_via_local(T a, T b) {
  T &ra = a;
  ra += b;
  T *pa = &ra;
  *pa += 2;
  const T &ca = *pa;
  auto &&fw = ca;
  return fw;
}

export template <class T> constexpr int ref_ptr_scalars(T x) {
  int n = int(x);
  int &rn = n;
  rn += 3;
  int *pn = &rn;
  *pn += 1;
  const int *cpn = pn;
  return *cpn;
}
