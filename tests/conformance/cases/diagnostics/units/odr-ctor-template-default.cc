struct X { X(int, int); X(int, int, int); };
X::X(int, int = 0) {}
template<class T> class D { X x = 0; };
D<int> d1;
