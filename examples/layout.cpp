struct Empty {};
struct alignas(16) Packet : Empty {
  unsigned int kind : 3;
  unsigned int : 2;
  unsigned int data : 5;
  unsigned int : 0;
  unsigned int ready : 1;
  int values[2];
};

int main() {
  Packet p{};
  p.kind = 2;
  p.values[1] = 40;
  auto read = [&p] { return p.kind + p.values[1]; };
  return read();
}
