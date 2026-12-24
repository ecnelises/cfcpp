template <class...> using Discard = void;
template <class T, class = void> struct Check {
  static constexpr int n = 40;
};
template <class T> struct Check<T, Discard<T &>> {
  static constexpr int n = 2;
};
template <class T> inline constexpr int pick = 0;
template <class T>
  requires(sizeof(T) == 1)
inline constexpr int pick<T *> = 1;
int main() { return Check<void>::n + Check<int>::n + pick<int *>; }
