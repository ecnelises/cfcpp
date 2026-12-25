template<class T = int> struct Inner;
template<class U = Inner<>> struct Outer;
template<class V = Outer<>> struct Box;
int read(int n = sizeof(Box<>*));
inline int check() { return read(); }
