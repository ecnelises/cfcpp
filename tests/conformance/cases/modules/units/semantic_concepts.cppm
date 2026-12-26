export module semantic_concepts;

namespace detail {
export template <class T> concept Aligned4 = alignof(T) >= 4;
}

export using detail::Aligned4;

export template <class T> concept Wide = sizeof(T) >= 4;
export template <int N> concept Positive = N > 0;
export template <class T, int Min = 4> concept AtLeast = sizeof(T) >= Min;
export template <class T, class... Ts>
concept NonEmptyWide = sizeof(T) >= 4 && sizeof...(Ts) > 0;

export int pick_value(int n) { return n; }
