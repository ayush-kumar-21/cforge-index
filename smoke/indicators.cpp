#include <indicators/progress_bar.hpp>
int main(){ indicators::ProgressBar b{indicators::option::BarWidth{10}}; b.set_progress(100); return !b.is_completed(); }
