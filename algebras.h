#ifndef ALGEBRAS_H_INCLUDED 
#define ALGEBRAS_H_INCLUDED

#include <cstdlib>
#include <mpi.h>

template <typename T>
class Vector
{
private:
    /* data */
public:
    int size;
    int parallel_size;
    T* datas;
    int proc_rank;
    int proc_size;

    Vector() : size(0), datas(nullptr), proc_rank(0), proc_size(1) {}
    Vector(int n, int rank, int nproc) : size(n), proc_rank(rank), proc_size(nproc) {
        if (size % (proc_size-1) != 0)
        {
            fprintf(stderr, "[ERREUR] La taille du vecteur (%d) doit être divisible par le nombre de processus - 1 (%d)\n", size, proc_size);
            exit(EXIT_FAILURE);
        }
        else {
            parallel_size = size / (proc_size-1);
        }
        allocate();
    }

    void allocate();
    void display();
    void master2procs();
    void procs2master();
};

template <typename T>
class Matrix
{
private:
    /* data */
public:
    int row_size;
    int col_size;
    T* datas;
    int proc_rank;
    int proc_size;

    void allocate();
    void display();
    void master2procs();
    void procs2master();
};

template <typename T>
Vector<T> sum(Vector<T> &a, Vector<T> &b)
{
    a.master2procs();
    b.master2procs();
    Vector<T> result(a.size, a.proc_rank, a.proc_size);
    for (int i = 0; i < a.parallel_size; ++i)
    {
        result.datas[i + (a.proc_rank - 1) * a.parallel_size] = a.datas[i + (a.proc_rank - 1) * a.parallel_size] + b.datas[i + (a.proc_rank - 1) * a.parallel_size];
    }
    result.procs2master();
    return result;
}

#endif // ALGEBRAS_H_INCLUDED