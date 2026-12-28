/* cf-test
purpose = "Match a pointer by the static type known in the throwing translation unit and convert it in a separately compiled handler."
clauses = ["except.handle", "conv.ptr", "conv.qual", "basic.link"]
units = ["units/catch_pointer_dispatch.cc"]
mode = "run"
result = 42
*/
struct Root {
  int x = 20;
};
struct Other {
  int y = 22;
};
struct Holder : virtual Root {
  int pad = 10;
};
struct Final : Other, Holder {
  long long end[5];
};
void raise(Holder *);
void raise_final(Final *);
void raise_value(int ***);
int main() {
  Final f;
  try {
    raise(&f);
  } catch (Other *) {
    return 1;
  } catch (const Root *p) {
    if (p != static_cast<Root *>(&f))
      return 2;
  } catch (...) {
    return 3;
  }
  try {
    raise_final(&f);
  } catch (Holder *p) {
    if (p != static_cast<Holder *>(&f))
      return 4;
  } catch (...) {
    return 5;
  }
  int *p = &f.x;
  int **q = &p;
  try {
    raise_value(&q);
  } catch (const int *const *const *pp) {
    return ***pp + f.y;
  } catch (...) {
    return 6;
  }
  return 7;
}
