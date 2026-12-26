export module semantic_var_partial;

export template <class T>
inline constexpr bool is_ptr_v = false;

template <class T>
inline constexpr bool is_ptr_v<T *> = true;

export template <class T>
inline constexpr int rank_v = 0;

template <class T>
inline constexpr int rank_v<T *> = 1;

template <class T>
inline constexpr int rank_v<const T *> = 2;

export template <class T>
inline constexpr int extent_v = 0;

template <class T, int N>
inline constexpr int extent_v<T[N]> = N;

export template <class T, class U>
inline constexpr bool is_same_v = false;

template <class T>
inline constexpr bool is_same_v<T, T> = true;

export template <class T>
inline constexpr int pick_v = 0;

template <class T>
  requires (sizeof(T) >= 4)
inline constexpr int pick_v<T *> = 4;
