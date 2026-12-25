template<class T = int> struct Inner;
template<class T = Inner<>> struct Link;
template<class A = Link<>, class B = Link<>> struct Outer { int value; };
inline int check() { return Outer<>{21}.value; }
int peer() { return check(); }
