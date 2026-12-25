template<class T = long> struct Box;
static Box<>* local;
inline int check() { return sizeof(Box<int>*) ? 21 : 0; }
int peer() { return check(); }
