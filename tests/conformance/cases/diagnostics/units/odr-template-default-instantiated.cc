template<class U = unsigned> int query(U);
template<int N = 2 + 1> int query();
template<class T> int check(T) { return query<>(); }
int left(){return check(0);}
