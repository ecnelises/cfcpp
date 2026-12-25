template<class T = int> struct Inner;
int read(int n = sizeof(Inner<>*));
inline int check() { return read(21); }
int peer() { return check(); }
