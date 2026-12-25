template<class T> struct Box { int read() { return T::missing; } };
int peer() { Box<int> b; return sizeof(b); }
