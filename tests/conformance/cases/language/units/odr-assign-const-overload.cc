struct Cell {
  int n = 0;
  void operator=(Cell&) { n = 17; }
  void operator=(const Cell&) { n = 25; }
};
struct Box {
  Cell c;
  Box& operator=(Box&) = default;
  Box& operator=(const Box&) = default;
};
int peer() { Box a{}, b{}; a = b; return a.c.n; }
