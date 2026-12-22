export module restricted;
export int scale(int);
module :private;
int local_factor = 6;
int scale(int n) { return n * local_factor; }
