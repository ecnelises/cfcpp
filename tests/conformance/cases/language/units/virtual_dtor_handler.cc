struct Root {
  ~Root() noexcept(false);
};
struct Arm : virtual Root {
  ~Arm() noexcept(false);
};
Arm::~Arm() noexcept(false) try {
} catch (int n) {
  throw n + 29;
}
