template<class T, class U = T> struct Box;
template<class V, class W> struct Box { W number; };
inline int check() { return Box<int>{21}.number; }
int peer() { return check(); }
