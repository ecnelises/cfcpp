template<class T> class X {
  int n = 42;

public:
  X();
  int get() const { return n; }
};
extern template class X<int>;
template<class T> X<T>::X() = default;
template class X<int>;
