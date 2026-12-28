export module selected_private_hidden;
template<class T> int inc(T n) { return int(n) + 1; }
export inline int call() { return inc(41); }
