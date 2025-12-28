#include "./headers/array_list.h"
#include <_stdlib.h>
#include <stdlib.h>

ArrayList *array_list_create(int initial_capacity) {
  if (initial_capacity < 1) {
    return NULL;
  }

  ArrayList *rv = (ArrayList *)malloc(sizeof(ArrayList));

  rv->_items = malloc(initial_capacity * sizeof(ArrayListItem));
  if (rv->_items == NULL) {
    free(rv);
    return NULL;
  }

  rv->size = 0;
  rv->capacity = initial_capacity;

  return rv;
}

void array_list_add(ArrayList *list, void *item) {
  if (item == NULL || list == NULL) {
    return;
  }

  if (list->size == list->capacity) {
    list->_items =
        realloc(list->_items, list->capacity * 2 * sizeof(ArrayListItem));
    list->capacity *= 2;
  }

  list->_items[list->size++].value = item;
}

void *array_list_get(const ArrayList *list, int index) {
  if (index >= list->size || index < 0) {
    return NULL;
  }

  return list->_items[index].value;
}

void array_list_delete(ArrayList *list, void *item) {
  if (list == NULL || list->size < 1 || item == NULL) {
    return;
  }

  for (size_t i = 0; i < list->size; ++i) {
    if (list->_items[i].value == item) {
      for (size_t j = i; j < list->size - 1; ++j) {
        list->_items[j] = list->_items[j + 1];
      }
      --list->size;
      break;
    }
  }
}

void quick_sort(ArrayList *list, int start, int end,
                int (*compare)(const void *a, const void *b));

void array_list_sort(ArrayList *list,
                     int (*compare)(const void *a, const void *b)) {
  quick_sort(list, 0, list->size - 1, compare);
}

void quick_sort(ArrayList *list, int start, int end,
                int (*compare)(const void *a, const void *b)) {
  if (list == NULL) {
    return;
  }

  if (end > list->size - 1 || end < 0 || start > list->size - 1 || start < 0 ||
      start >= end) {
    return;
  }

  const int pivot_idx = (end - start) / 2 + start;
  const void *pivot = list->_items[pivot_idx].value;
  int i = start, j = end;
  void *swap = NULL;

  while (i <= j) {
    while (compare(list->_items[i].value, pivot) < 0)
      ++i;
    while (compare(list->_items[j].value, pivot) > 0)
      --j;

    if (i <= j) {
      swap = list->_items[i].value;
      list->_items[i++].value = list->_items[j].value;
      list->_items[j--].value = swap;
    }
  }

  quick_sort(list, start, j, compare);
  quick_sort(list, i, end, compare);
}

void array_list_clear(ArrayList *list) {
  if (list == NULL || list->size < 1) {
    return;
  }

  for (size_t i = 0; i < list->size; ++i) {
    free(list->_items[i].value);
  }

  list->size = 0;
}

void array_list_free(ArrayList *list) {
  if (list == NULL) {
    return;
  }

  if (list->_items != NULL) {
    for (int i = 0; i < list->size; ++i) {
      free(list->_items[i].value);
    }

    free(list->_items);
  }

  free(list);
}
