int pick(int value = 21);
int outer(int v = pick());
inline int read() { return outer(); }
