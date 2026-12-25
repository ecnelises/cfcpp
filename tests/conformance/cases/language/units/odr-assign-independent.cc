struct Cell {
  int n = 0;
  void operator=(const Cell&) { n = 21; }
  void operator=(Cell&&) { n = 41; }
};
struct Box { Cell c; };
int peer() { Box a{}, b{}; a = b; return a.c.n; }
