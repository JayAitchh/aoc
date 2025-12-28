#include "src/headers/array_list.h"
#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  size_t size;
  bool seen;
} Circuit;

typedef struct Junction {
  size_t x, y, z;
  double_t dist_closest;
  struct Junction *closest;
  Circuit *circuit;
  bool processed;
} Junction;

int compare(const void *a, const void *b) {
  return ((Junction *)a)->dist_closest - ((Junction *)b)->dist_closest;
}

double_t compute_distance(Junction *a, Junction *b) {
  return sqrt(pow(abs((int)a->x - (int)b->x), 2) +
              pow(abs((int)a->y - (int)b->y), 2) +
              pow(abs((int)a->z - (int)b->z), 2));
}

void calculate_closest(ArrayList *junctions) {
  if (junctions == NULL) {
    return;
  }

  Junction *ith, *jth;
  double_t calc_dist = 0;
  for (size_t i = 0; i < junctions->size; ++i) {
    ith = array_list_get(junctions, i);
    for (size_t j = 0; j < junctions->size; ++j) {
      jth = array_list_get(junctions, j);
      calc_dist = compute_distance(ith, jth);
      if (i != j && calc_dist < ith->dist_closest) {
        ith->closest = jth;
        ith->dist_closest = calc_dist;
      }
    }
  }
}

int compare_ints(const void *a, const void *b) {
  return *(size_t *)b - *(size_t *)a;
}

ArrayList *parse_input(FILE *input) {
  if (input == NULL) {
    return NULL;
  }

  fseek(input, 0, SEEK_END);
  const ssize_t file_len = ftell(input);
  fseek(input, 0, 0);

  char *line = NULL;
  size_t allocated = 0;
  const ssize_t read = getline(&line, &allocated, input);
  const ssize_t line_count = file_len / read;

  ArrayList *rv = array_list_create(line_count);

  Junction *curr;
  for (size_t i = 0; i <= line_count; ++i) {
    curr = (Junction *)malloc(sizeof(Junction));
    curr->x = strtoul(strtok(line, ","), NULL, 10);
    curr->y = strtoul(strtok(NULL, ","), NULL, 10);
    curr->z = strtoul(strtok(NULL, ","), NULL, 10);
    curr->dist_closest = DBL_MAX;
    curr->closest = NULL;
    curr->circuit = malloc(sizeof(Circuit));
    curr->circuit->size = 1;
    curr->circuit->seen = false;
    curr->processed = false;

    array_list_add(rv, curr);
    getline(&line, &allocated, input);
  }

  return rv;
}

int main() {
  FILE *input = fopen("data/test.txt", "r");
  if (input == NULL) {
    return EXIT_FAILURE;
  }

  ArrayList *junctions = parse_input(input);
  if (junctions == NULL) {
    return EXIT_FAILURE;
  }

  calculate_closest(junctions);
  array_list_sort(junctions, &compare);

  Junction *curr;
  for (size_t i = 0; i < junctions->size; ++i) {
    curr = array_list_get(junctions, i);
    printf("[%zu]: %zu,%zu,%zu | Closest: %zu, %zu, %zu (dist = %02f)\n", i + 1,
           curr->x, curr->y, curr->z, curr->closest->x, curr->closest->y,
           curr->closest->z, curr->dist_closest);

    if (curr->processed == false && curr->circuit != curr->closest->circuit) {
      if (curr->circuit->size > curr->closest->circuit->size) {
        curr->closest->circuit = curr->circuit;
      } else {
        curr->circuit = curr->closest->circuit;
      }

      curr->processed = true;
      ++curr->circuit->size;
    }
  }

  ArrayList *sizes = array_list_create(junctions->size);
  for (size_t i = 0; i < junctions->size; ++i) {
    curr = array_list_get(junctions, i);
    if (curr->circuit->seen == false) {
      array_list_add(sizes, &curr->circuit->size);
      curr->circuit->seen = true;
    }
  }

  array_list_sort(sizes, &compare_ints);
  for (size_t i = 0; i < sizes->size; ++i) {
    size_t *curr = (size_t *)array_list_get(sizes, i);
    printf("%lu ", *curr);
  }
  printf("\n");
  printf("Part one: %lu\n", *(size_t *)array_list_get(sizes, 0) *
                                *(size_t *)array_list_get(sizes, 1) *
                                *(size_t *)array_list_get(sizes, 2));

  array_list_free(junctions);
  return EXIT_SUCCESS;
}
