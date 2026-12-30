template<class T> struct Key { static int n; };
template<> int Key<int>::n;
template<class T> int Key<T>::n = 2;
template<> int Key<int>::n = 40;
