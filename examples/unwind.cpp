int order;

struct Guard {
  int id;
  ~Guard() { order = order * 10 + id; }
};

void attempt() {
  Guard outer{1};
  try {
    Guard inner{2};
    throw 20;
  } catch (int &value) {
    ++value;
    throw;
  }
}

int main() {
  try {
    attempt();
  } catch (int value) {
    return order + value;
  }
  return 0;
}
