export module semantic_memberid_freeempty;
int pick(int) { return 0; }
template<class T> int pick(T t) { return t; }
export template<class T> int eval(T t) { return pick<>(t); }
