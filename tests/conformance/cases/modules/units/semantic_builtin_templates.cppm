export module semantic_builtin_templates;

export template <int N> using UInt = unsigned;
export template <int N> using UIntFull = unsigned int;
export template <int N> using ULong = unsigned long;
export template <int N> using ULLong = unsigned long long;
export template <int N> using SChar = signed char;
export template <int N> using ShortInt = short int;
export template <int N> using LDouble = long double;
export template <int N> using ConstULongArr = const unsigned long[N];

export template <int N> struct PackedBits {
  unsigned lo : N;
  unsigned int hi : 8 - N;
  unsigned long long wide = 0;
  const unsigned short tag = 7;
};

export template <class T> struct TagPair {
  unsigned long id;
  T value;
};
