int read(long);
template<class T = int> struct Inner;
int read(int n = sizeof(Inner<>*));
inline int check() { return read(21L); }
int peer() { return check(); }
