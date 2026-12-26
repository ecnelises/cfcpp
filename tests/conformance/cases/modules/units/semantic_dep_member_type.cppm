export module semantic_dep_member_type;

export struct IntBox {
  using value_type = int;
  struct Inner {
    using type = long;
  };
};

export struct BaseTraits {
  using tag_type = short;
};

export struct DerivedBox : BaseTraits {
  using value_type = int;
};

export template <class T> using ValueOf = typename T::value_type;
export template <class T> using DeepType = typename T::Inner::type;
export template <class T> using TagOf = typename T::tag_type;

export template <class T> struct Wrap {
  using value_type = T;
  T v;
};

export template <class T> using WrapVal = typename Wrap<T>::value_type;

export template <class T> struct Holder {
  using elem_t = typename T::value_type;
  typename T::value_type x;
  constexpr Holder(const typename T::value_type &v) : x(v) {}
  constexpr typename T::value_type get() const { return x; }
};

export template <class T>
constexpr typename T::value_type identity(typename T::value_type x) {
  return x;
}

export template <class T> struct SelfAlias {
  using value_type = T;
  T v;
  constexpr typename SelfAlias::value_type read() const { return v; }
};
