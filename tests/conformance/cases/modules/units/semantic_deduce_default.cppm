export module semantic_deduce_default;

export template<class T, int N = sizeof(T)> struct Width {};
export template<class T, auto Tag = 42u> struct Tagged {};
export template<int N, int Step = N + 1, int Count = Step * N> struct Grid {};
export template<class T, double Rate = -0.0> struct Scaled {};
export template<class T, int *Ptr = nullptr> struct Pointer {};
