export module nested_member_class;

export template <class T = int> struct Outer {
  template <class U = T> struct Inner {
    static constexpr int value = 1;
    int read() const { return value; }
  };
};

template <> template <> struct Outer<int>::Inner<long> {
  static constexpr int value = 20;
  int read() const { return value; }
};

namespace api {
export template <class T = int> struct Box {
  template <class U = T> struct Cell {
    static constexpr int value = 2;
  };
};
} // namespace api
