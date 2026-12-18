#include <mpegfile.h>
#include <tstring.h>
int main(){ TagLib::String s("abc"); TagLib::MPEG::File f("/nonexistent/none.mp3"); return s.size()!=3 || f.isValid(); }
