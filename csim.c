// student id: 2025201736
// please change the above line to your student id

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>

void printSummary(int hits, int misses, int evictions)
{
  printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
  FILE *output_fp = fopen(".csim_results", "w");
  assert(output_fp);
  fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
  fclose(output_fp);
}

void printHelp(const char *name)
{
  printf(
      "Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n"
      "Options:\n"
      "  -h         Print this help message.\n"
      "  -v         Optional verbose flag.\n"
      "  -s <num>   Number of set index bits.\n"
      "  -E <num>   Number of lines per set.\n"
      "  -b <num>   Number of block offset bits.\n"
      "  -t <file>  Trace file.\n\n"
      "Examples:\n"
      "  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n"
      "  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n",
      name, name, name);
}

typedef struct {
  int valid;
  unsigned long long tag;
  unsigned long long lru;
} CacheLine;

typedef struct {
  int s;
  int E;
  int b;
  unsigned long long S;
  CacheLine **lines;
  unsigned long long clock;
} Cache;

static Cache *initCache(int s, int E, int b)
{
  Cache *c = (Cache *)malloc(sizeof(Cache));
  assert(c);
  c->s = s;
  c->E = E;
  c->b = b;
  c->S = 1ULL << s;
  c->clock = 0;
  c->lines = (CacheLine **)malloc(sizeof(CacheLine *) * c->S);
  assert(c->lines);
  for (unsigned long long i = 0; i < c->S; i++) {
    c->lines[i] = (CacheLine *)malloc(sizeof(CacheLine) * (size_t)E);
    assert(c->lines[i]);
    for (int j = 0; j < E; j++) {
      c->lines[i][j].valid = 0;
      c->lines[i][j].tag = 0;
      c->lines[i][j].lru = 0;
    }
  }
  return c;
}

static void freeCache(Cache *c)
{
  if (!c) return;
  for (unsigned long long i = 0; i < c->S; i++)
    free(c->lines[i]);
  free(c->lines);
  free(c);
}

static int accessCache(Cache *c, unsigned long long addr,
                       int *hits, int *misses, int *evictions, int verbose)
{
  unsigned long long set = (addr >> c->b) & ((1ULL << c->s) - 1);
  unsigned long long tag = addr >> (c->s + c->b);

  CacheLine *setLines = c->lines[set];
  c->clock++;

  for (int i = 0; i < c->E; i++) {
    if (setLines[i].valid && setLines[i].tag == tag) {
      setLines[i].lru = c->clock;
      (*hits)++;
      if (verbose) printf(" hit");
      return 1;
    }
  }

  (*misses)++;
  if (verbose) printf(" miss");

  for (int i = 0; i < c->E; i++) {
    if (!setLines[i].valid) {
      setLines[i].valid = 1;
      setLines[i].tag = tag;
      setLines[i].lru = c->clock;
      return 0;
    }
  }

  int victim = 0;
  unsigned long long oldest = setLines[0].lru;
  for (int i = 1; i < c->E; i++) {
    if (setLines[i].lru < oldest) {
      oldest = setLines[i].lru;
      victim = i;
    }
  }
  setLines[victim].tag = tag;
  setLines[victim].lru = c->clock;
  (*evictions)++;
  if (verbose) printf(" eviction");
  return -1;
}

int main(int argc, char *argv[])
{
  int s = -1, E = -1, b = -1;
  int verbose = 0;
  const char *tracefile = NULL;
  int opt;

  while ((opt = getopt(argc, argv, "hvs:E:b:t:")) != -1) {
    switch (opt) {
      case 'h':
        printHelp(argv[0]);
        return 0;
      case 'v':
        verbose = 1;
        break;
      case 's':
        s = atoi(optarg);
        break;
      case 'E':
        E = atoi(optarg);
        break;
      case 'b':
        b = atoi(optarg);
        break;
      case 't':
        tracefile = optarg;
        break;
      default:
        printHelp(argv[0]);
        return 1;
    }
  }

  if (s < 0 || E <= 0 || b < 0 || tracefile == NULL) {
    printf("%s: Missing required command line argument\n", argv[0]);
    printHelp(argv[0]);
    return 1;
  }

  FILE *fp = fopen(tracefile, "r");
  if (!fp) {
    printf("%s: No such file or directory\n", tracefile);
    return 1;
  }

  Cache *cache = initCache(s, E, b);

  int hits = 0, misses = 0, evictions = 0;

  char op;
  unsigned long long addr;
  int size;
  int reg;

  while (fscanf(fp, " %c %llx,%d %d", &op, &addr, &size, &reg) == 4) {
    switch (op) {
      case 'L':
      case 'S':
        if (verbose) printf("%c %llx,%d", op, addr, size);
        accessCache(cache, addr, &hits, &misses, &evictions, verbose);
        if (verbose) printf("\n");
        break;
      case 'M':
        if (verbose) printf("%c %llx,%d", op, addr, size);
        accessCache(cache, addr, &hits, &misses, &evictions, verbose);
        accessCache(cache, addr, &hits, &misses, &evictions, verbose);
        if (verbose) printf("\n");
        break;
      case 'I':
        break;
      default:
        break;
    }
  }

  fclose(fp);
  freeCache(cache);

  printSummary(hits, misses, evictions);
  return 0;
}