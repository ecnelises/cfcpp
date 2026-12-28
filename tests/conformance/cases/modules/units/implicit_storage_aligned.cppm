export module implicit_storage_aligned;
export struct alignas(64) D {
  virtual ~D() = default;
  int n = 42;
};
