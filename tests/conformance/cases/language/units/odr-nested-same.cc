template<class T = int> struct Inner;
template<class U = Inner<>> struct Outer { int value; };
inline int check() { return Outer<>{21}.value; }
int peer() { return check(); }
