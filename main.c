#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *path, size_t *out_size)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long size = ftell(f);
    if (size < 0) { fclose(f); return NULL; }
    rewind(f);

    char *buf = malloc((size_t)size + 1);   
    if (!buf) { fclose(f); return NULL; }

    size_t n = fread(buf, 1, (size_t)size, f);
    fclose(f);

    if (n != (size_t)size) { free(buf); return NULL; }

    buf[size] = '\0';                       
    if (out_size) *out_size = (size_t)size;
    return buf;
}

char *get_line(char *buf, size_t len, size_t line_no, size_t *out_len)
{
    char *p = buf;
    const char *end = buf + len;

    for (size_t i = 0; i < line_no; i++) {
        char *nl = NULL;
        for (char *q = p; q < end; q++) {
            if (*q == '\n') { nl = q; break; }
        }
        if (!nl) return NULL;          
        p = nl + 1;
        if (p == end) return NULL;     
    }

    const char *le = p;
    while (le < end && *le != '\n') le++;

    size_t ll = (size_t)(le - p);
    if (ll > 0 && p[ll - 1] == '\r') ll--;

    *out_len = ll;
    return p;
}

int main() {
  char* hello = "Hello,World";
  size_t len;
  char *data = read_file("main.c", &len);
  char buffer[20401];
  snprintf(buffer,sizeof(buffer),"%s",data);
  size_t more_len;
  char* wanted_line = get_line(buffer,sizeof(buffer),53,&more_len);
  int counted = 0;
  for (int i = 0; i < more_len; i++) {
      if (wanted_line[i] != '"') continue;
      i++;
      while (i < more_len && wanted_line[i] != '"') {
          counted++;
          i++;
      }
  }
  for (unsigned long long i = 0; i < counted; i++) {
    fputc(hello[(int)i],stdout);
  }
}
