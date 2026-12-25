export module semantic_explicit_object;

export struct Counter {
  int value = 0;
  int read(this const Counter &self, int delta);
  void add(this Counter &self, int delta);
  int consume(this Counter &&self);
  int snapshot(this Counter self, int scale);
};

int Counter::read(this const Counter &self, int delta) {
  return self.value + delta;
}

void Counter::add(this Counter &self, int delta) { self.value += delta; }

int Counter::consume(this Counter &&self) { return self.value + 5; }

int Counter::snapshot(this Counter self, int scale) {
  self.value *= scale;
  return self.value;
}
