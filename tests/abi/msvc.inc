extern int counter;
extern int data[3];
int add(const int &, const int &);
long long add(long long, int);
State call(Callback, int &, const int &, State);
double mix(int, double, float, long long, int, double, short, unsigned char);
struct Number {
  int n;
  static int count;
  explicit Number(int);
  ~Number();
  static int scale(int);
  int get() const &;
  int operator+(int) const;
  Number &set(int);
};
Number *choose(Number *, Number *);
int run();
