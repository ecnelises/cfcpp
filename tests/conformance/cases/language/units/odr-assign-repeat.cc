struct Cell {
  int n = 0;
  void operator=(const Cell&) { n = 21; }
  void operator=(Cell&&) { n = 41; }
};
struct Box { Cell c; };
int peer() { Box a{}, b{}; a = b; b = a; return a.c.n; }
