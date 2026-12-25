template<class T = int> struct Inner;
#define VALUE(T) (sizeof(T<int>*) + sizeof(T<>*))
int read(int n = VALUE(Inner));
inline int check() { return read(); }
