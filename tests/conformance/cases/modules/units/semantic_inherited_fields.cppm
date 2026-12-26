export module semantic_inherited_fields;

export struct TagBase {
  int tag;
  constexpr TagBase(int t) : tag(t) {}
};

export template <class T> struct ValueBase {
  T val;
  constexpr ValueBase(T v) : val(v) {}
};

export template <class T> struct ConcreteDerived : TagBase {
  T extra;
  constexpr ConcreteDerived(T e) : TagBase(30), extra(e) {}
  constexpr T total() const { return tag + extra; }
};

export template <class T> struct DepDerived : ValueBase<T> {
  T bonus;
  constexpr DepDerived(T v, T b) : ValueBase<T>(v), bonus(b) {}
  constexpr T sum() const { return this->val + bonus; }
};

export template <class T> struct EmptyDepDerived : ValueBase<T> {
  constexpr EmptyDepDerived(T v) : ValueBase<T>(v) {}
  constexpr T read() const { return this->val; }
};
