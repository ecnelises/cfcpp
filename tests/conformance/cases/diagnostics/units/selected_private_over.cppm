export module selected_private_over;
int pick(long n) { return int(n); }
int pick(short n) { return n; }
export inline int call(int n) { return pick(long(n)); }
