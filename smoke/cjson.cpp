#include <cJSON.h>
int main(){ cJSON* j=cJSON_Parse("{\"a\":1}"); int ok=j&&cJSON_GetObjectItem(j,"a")->valueint==1; cJSON_Delete(j); return !ok; }
