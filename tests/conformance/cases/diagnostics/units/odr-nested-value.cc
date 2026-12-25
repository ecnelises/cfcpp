template<int N = 21> using Erase = int;
template<class U = Erase<>> struct Outer;
inline int check() { return sizeof(Outer<>*); }
