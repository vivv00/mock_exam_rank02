#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/* Comparator: ascending, 42-style (non-zero if in correct order) */
int cmp_asc(int a, int b) { return (a <= b); }

/* ==== Small list helpers for testing (tester-only) ==== */
static t_list *node_new(int v)
{
    t_list *n = (t_list *)malloc(sizeof(*n));
    if (!n) return NULL;
    n->data = v;
    n->next = NULL;
    return n;
}

static void list_free(t_list *head)
{
    while (head) {
        t_list *n = head->next;
        free(head);
        head = n;
    }
}

static int list_len(t_list *head)
{
    int n = 0;
    while (head) { n++; head = head->next; }
    return n;
}

static t_list *list_from_array(const int *a, int n)
{
    t_list *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        t_list *nd = node_new(a[i]);
        if (!nd) { list_free(head); return NULL; }
        if (!head) head = tail = nd;
        else { tail->next = nd; tail = nd; }
    }
    return head;
}

static void print_list(const char *label, t_list *head)
{
    printf("%s", label);
    printf("[");
    for (int i = 0; head; head = head->next, i++) {
        if (i) printf(", ");
        printf("%d", head->data);
    }
    printf("]\n");
}

static int is_sorted_with_cmp(t_list *head, int (*cmp)(int,int))
{
    if (!head) return 1;
    while (head->next) {
        if (!cmp(head->data, head->next->data)) return 0;
        head = head->next;
    }
    return 1;
}

/* Checks that the multiset of values matches expected (order-agnostic). */
static int multiset_equals(t_list *head, const int *expected, int n)
{
    int len = list_len(head);
    if (len != n) return 0;

    int *got = (int *)malloc(sizeof(int)*len);
    int *exp = (int *)malloc(sizeof(int)*n);
    if (!got || !exp) { free(got); free(exp); return 0; }

    t_list *tmp = head;
    for (int i = 0; i < len; i++) { got[i] = tmp->data; tmp = tmp->next; }
    memcpy(exp, expected, sizeof(int)*n);

    int cmp_int(const void *x, const void *y) {
        int a = *(const int*)x, b = *(const int*)y;
        return (a > b) - (a < b);
    }
    qsort(got, len, sizeof(int), cmp_int);
    qsort(exp, n, sizeof(int), cmp_int);

    int ok = 1;
    for (int i = 0; i < n; i++) if (got[i] != exp[i]) { ok = 0; break; }

    free(got);
    free(exp);
    return ok;
}

/* ==== Single test runner ==== */
static void run_test(const char *name, const int *input, int n,
                     const int *expected_sorted /* ascending */)
{
    int pass = 1;

    t_list *lst = list_from_array(input, n);
    if (!lst && n != 0) {
        printf("%s: FAILED ❌ (allocation in tester)\n\n");
        return;
    }

    printf("=== %s ===\n", name);
    print_list("Input : ", lst);

    int before_len = list_len(lst);
    t_list *sorted = ft_sort_list(lst, cmp_asc);

    int after_len = list_len(sorted);
    if (before_len != after_len) {
        pass = 0;
        printf("Length mismatch: before=%d, after=%d\n", before_len, after_len);
    }

    if (!is_sorted_with_cmp(sorted, cmp_asc)) {
        pass = 0;
        printf("Order  : NOT sorted ascending by cmp_asc\n");
    }

    if (!multiset_equals(sorted, expected_sorted, n)) {
        pass = 0;
        printf("Values : Multiset mismatch (lost/duplicated/changed values)\n");
    }

    print_list("Output: ", sorted);
    printf("Result: %s %s\n\n", pass ? "PASSED" : "FAILED", pass ? "✅" : "❌");

    list_free(sorted);
}

/* ==== Main: a suite of cases ==== */
int main(void)
{
    /* 1) Empty list */
    { const int in[] = {}; const int ex[] = {}; run_test("Empty list", in, 0, ex); }

    /* 2) Single element */
    { const int in[] = {42}; const int ex[] = {42}; run_test("Single", in, 1, ex); }

    /* 3) Already sorted */
    { const int in[] = {1,2,3,4,5}; const int ex[] = {1,2,3,4,5}; run_test("Already sorted", in, 5, ex); }

    /* 4) Reverse order */
    { const int in[] = {5,4,3,2,1}; const int ex[] = {1,2,3,4,5}; run_test("Reverse order", in, 5, ex); }

    /* 5) With duplicates */
    { const int in[] = {3,1,2,3,2,1}; const int ex[] = {1,1,2,2,3,3}; run_test("Duplicates", in, 6, ex); }

    /* 6) Negatives and zeros */
    { const int in[] = {0,-2,5,-1,0,3}; const int ex[] = {-2,-1,0,0,3,5}; run_test("Negatives & zeros", in, 6, ex); }

    /* 7) Mixed large/small */
    { const int in[] = {1000,-1000,42,42,7,8,-1}; const int ex[] = {-1000,-1,7,8,42,42,1000}; run_test("Mixed values", in, 7, ex); }

    return 0;
}
