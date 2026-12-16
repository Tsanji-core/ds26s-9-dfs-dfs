#include "my_qsort.h"

/*
  quicksort эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
*/
#ifndef CUTOFF
#define CUTOFF 10
#endif

static int init_seed = 0;  // Random seed 1 удаа эхлүүлнэ

/*
  Оруулан эрэмбэлэх функц (БУУРАХ дарааллаар).
*/
static void insertion_sort(int a[], int lo, int hi)
{
        int i, j, v;
        for (i = lo + 1; i <= hi; i++) {
                v = a[i];
                for (j = i - 1; j >= lo && a[j] < v; j--)
                        a[j + 1] = a[j];
                a[j + 1] = v;
        }
}

/*
  Хоёр утгыг хооронд солих функц
*/
static void swap(int *a, int *b)
{
        int tmp = *a;
        *a = *b;
        *b = tmp;
}

/*
  [lo, hi] завсрыг санамсаргүйгээр холих функц.
*/
static void random_shuffle(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (init_seed == 0) {
        srand(time(NULL));
        init_seed = 1;
    }

    int i, j;

    for (i = hi; i > lo; i--) {
        j = lo + rand() % (i - lo + 1);
        swap(&a[i], &a[j]);
    }
}

/*
  1-pivot хурдан эрэмбэлэх функц (буурах дараалал, 3-way partition).
  Давхардсан утга олонтай (жишээ нь хэмжээ 1-тэй бүрдэл) үед ч хурдан.
*/
static void _single_pivot_qsort(int a[], int lo, int hi)
{
        if (hi - lo + 1 <= CUTOFF) {
                insertion_sort(a, lo, hi);
                return;
        }

        int v = a[lo];
        int lt = lo, gt = hi, i = lo + 1;

        while (i <= gt) {
                if (a[i] > v)
                        swap(&a[lt++], &a[i++]);
                else if (a[i] < v)
                        swap(&a[i], &a[gt--]);
                else
                        i++;
        }
        /* a[lo..lt-1] > v, a[lt..gt] == v, a[gt+1..hi] < v */
        _single_pivot_qsort(a, lo, lt - 1);
        _single_pivot_qsort(a, gt + 1, hi);
}

/*
  wrapper function for _single_pivot_qsort
 */
void single_pivot_qsort(int a[], int lo, int hi)
{
        random_shuffle(a, lo, hi);
        _single_pivot_qsort(a, lo, hi);
}

/*
  Dual-pivot хурдан эрэмбэлэх функц (энэ даалгаварт шаардлагагүй)
*/
static void _dual_pivot_qsort(int a[], int lo, int hi)
{
        /*
          Энд dual-pivot quicksort хэрэгжүүл
        */
	
}
void dual_pivot_qsort(int a[], int lo, int hi)
{
        random_shuffle(a, lo, hi);
        _dual_pivot_qsort(a, lo, hi);
}
