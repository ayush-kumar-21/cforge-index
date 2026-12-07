#include <httplib.h>
int main(){ httplib::Server s; httplib::Client c("localhost",1); return c.host().empty(); }
