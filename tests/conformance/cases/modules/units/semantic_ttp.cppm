export module semantic_ttp;

export template <class T> struct Box {
  T value;
};

export template <template <class> class C, class T> using Wrap = C<T>;

export template <template <class> class C, class T> struct Rebind {
  C<T> inner;
  constexpr auto get() const { return inner.value; }
};

export template <template <class> class C, class T>
constexpr auto unwrap(const C<T> &b) {
  return b.value;
}

export template <class... Ts> struct Types {};
export template <int... Ns> struct Values {};
export template <class T, int... Ns> struct Tagged {};

export template <template <class...> class C> using Empty = C<>;
export template <template <class...> class C, class T>
using Triple = C<T, long, T>;
export template <template <int...> class C, int N>
using Sequence = C<N, N + 1, N + 2>;
export template <template <class, int...> class C, class T, int N>
struct Group {
  C<T> empty;
  C<T, N, N + 1> pair;
};

export template <template <class...> class C, class... Ts>
using Forward = C<Ts...>;
export template <template <int...> class C, int... Ns>
using Prepend = C<1, Ns...>;
export template <template <class, int...> class C, class T, int... Ns>
struct Batch {
  C<T, Ns...> data;
};

export template <template <class...> class C, class... Ts>
using Pointers = C<const Ts*..., Ts&...>;
export template <template <int...> class C, int... Ns>
using Neighbors = C<(Ns - 1)..., 0, (Ns + 1)...>;
export template <template <class, int...> class C, class T, int... Ns>
struct Adjusted {
  C<const T*, (Ns * 2)...> values;
};

export template <template <class...> class C, class... Ts>
using Boxes = C<Box<Ts>...>;
export template <template <class...> class C, class T>
using One = C<Box<T>>;

export template <template <class> class F, class T>
struct Wrapper { F<T> data; };
export template <template <template <class> class, class> class W,
                 template <class> class F, class T>
using Apply = W<F, T>;

export template <class T, class U = short> struct Pair { T first; U second; };
export template <template <class X, class Y = X*> class C, class T>
using WithDefault = C<T>;
export template <int I, int J = 1> struct Count { int data[J]; };
export template <template <int I = 20, int J = I + 2> class C>
using Counts = C<>;
export template <template <int I = 20, int J = I + 2> class C, int N>
using Offset = C<N>;

struct Outer {};
export template <class Outer, template <class X, class Y = const Outer*> class C>
using OuterType = C<int>;
export template <int N, template <int I, int J = N + I> class C>
using OuterValue = C<2>;
export template <template <int I, int J> requires (J > I) class C, int N>
using Checked = C<1, N>;

export template <class U, template <class, class = U> class F>
using WrapPair = F<int>;
export template <int V, template <int I, int = I + V> class F>
using WrapCount = F<2>;
export template <class T,
                 template <class A, template <class X, class = T*> class F> class W,
                 template <class, class> class F>
using DeepType = W<T, F>;
export template <int N,
                 template <int M, template <int I, int = I + M + N> class F> class W,
                 template <int, int> class F>
using DeepValue = W<N, F>;

export template <int Limit,
                 template <int I, int J = I + 1> requires (J > Limit) class C,
                 int K>
using Above = C<K>;
