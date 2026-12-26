export module semantic_postfix_calls;

export constexpr int read_val(const int *p) { return *p; }

export template <class T> struct Pair {
  T a;
  T b;
  constexpr T sum() const { return a + b; }
  constexpr Pair scaled(T k) const { return {a * k, b * k}; }
  constexpr T dot(const Pair &o) const { return a * o.a + b * o.b; }
  constexpr T via_addr() const { return read_val(&a) + read_val(&b); }
};

export template <class T> struct Child : Pair<T> {
  T extra;
  constexpr T total() const { return this->sum() + extra; }
};

export template <class T>
constexpr T combine(const Pair<T> &a, const Pair<T> *p) {
  return a.scaled(2).dot(*p) + p->sum();
}

export template <class T> constexpr T deref_add(const T *p, int i) {
  return *p + *(p + i);
}

export constexpr int eval_pair(const Pair<int> &a, const Pair<int> *p) {
  return a.sum() + p->sum();
}

export constexpr int read_ptr(const int *p) { return *p; }
