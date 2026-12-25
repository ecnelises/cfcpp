constexpr int size(int) { return 1; }
template<class T, int N = size(T{})> int query(T);
template<class T> int check(T x) { return query(x); }
int left(){return check(0);}
