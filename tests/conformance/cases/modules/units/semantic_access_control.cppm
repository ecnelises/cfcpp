export module semantic_access_control;

export struct Base {
  int val;
  constexpr Base(int v) : val(v) {}
  int get_val() const;
};

int Base::get_val() const { return val; }

export class Account {
  int secret = 3;
  int derived = secret + 4;
  int secret_add(int x) const;

protected:
  int bonus = 10;
  int protected_get() const;

public:
  constexpr Account(int s, int b) : secret(s), bonus(b) {}
  int total() const;
};

int Account::secret_add(int x) const { return secret + x; }
int Account::protected_get() const { return bonus; }
int Account::total() const { return secret_add(derived) + protected_get(); }

export struct ProtectedDerived : protected Base {
  constexpr ProtectedDerived(int v) : Base(v) {}
  int read_base() const;
};

int ProtectedDerived::read_base() const { return get_val(); }

export struct PrivateDerived : private Base {
  constexpr PrivateDerived(int v) : Base(v) {}
  int read_private_base() const;
};

int PrivateDerived::read_private_base() const { return get_val(); }
