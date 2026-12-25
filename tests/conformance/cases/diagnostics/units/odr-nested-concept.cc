template<class T = int> struct Inner;
template<class T = Inner<>> concept Check = sizeof(T*) > 0;
inline bool valid() { return Check<>; }
