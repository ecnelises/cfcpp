union Storage {
  int other;
  int data[2];
};

int main() {
  Storage value{.other = 0};
  value.data[0] = 1;
  int *second = &value.data[1];
  *second = 41;
  return value.data[0] + *second;
}
