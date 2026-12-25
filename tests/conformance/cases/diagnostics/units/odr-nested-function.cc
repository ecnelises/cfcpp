template<class T = int> struct Inner;
template<class T = Inner<>> int read();
inline int check() { return read<>(); }
