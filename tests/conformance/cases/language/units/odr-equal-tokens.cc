#define CONTENT int n;
struct Item { CONTENT };
inline int read(Item x) { return x.n; }
int peer() { return read({21}); }
