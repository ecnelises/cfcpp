export module expose_noninline_class;
static int hidden(int x) { return x + 1; }
export struct Account {
  int n;
  Account(int x) : n(hidden(x)) {}
  int read() const { return hidden(n); }
  int update(int x);
  friend int inspect(Account a) { return hidden(a.n); }
};
int Account::update(int x) { return hidden(n + x); }
