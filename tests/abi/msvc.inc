extern int counter;
extern int data[3];
int add(const int &, const int &);
long long add(long long, int);
State __fastcall call(Callback, int &, const int &, State);
long double __stdcall measure(Sample, signed __int8, unsigned __int16,
                              __int32, __int64);
double mix(int, double, float, long long, int, double, short, unsigned char);
Empty mark(Empty, int &);
Byte bump(Byte);
Half bump(Half);
Single bump(Single);
Pair flip(Pair);
Triple collect(Byte, Half, Single, Pair, Triple, Small);
struct Number {
  int n;
  static int count;
  explicit Number(int);
  ~Number();
  static int scale(int);
  int __thiscall get() const &;
  int operator+(int) const;
  Number &set(int);
  Pair split(int) const;
  Single scale(Single);
  Triple range(int, int) const;
  static Pair fill(int);
};
Number make(int);
struct Lifetime {
  static int destroyed;
  int n;
  ~Lifetime();
};
int take(Lifetime);
struct Copy {
  static int count;
  int n;
  explicit Copy(int);
  Copy(const Copy &);
  ~Copy();
};
int inspect(Copy);
Number *choose(Number *, Number *);
int run();
