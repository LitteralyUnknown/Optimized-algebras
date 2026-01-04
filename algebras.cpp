#include <stdio.h>
#include "algebras.h"

template <typename T>
void Vector<T>::allocate()
{
    datas = new T[size];
}

template <typename T>
void Vector<T>::display()
{
    for (int i = 0; i < size; i++)
    {
        printf("%f \n", static_cast<double>(datas[i]));
    }
    printf("\n");
}

template <typename T>
void Vector<T>::master2procs()
{
    if (proc_rank == 0)
    {
        for (int i = 0; i < parallel_size; i++)
        {
            for (int p = 1; p < proc_size; p++)
            {
                // Send the chunk for process p
                MPI_Send(&datas[i + (p - 1) * parallel_size], 1, MPI_DOUBLE, p, 0, MPI_COMM_WORLD);
            }
        }
    }
    else
    {

        for (int i = 0; i < parallel_size; i++)
        {
            // Receive the chunk for this process
            MPI_Recv(&datas[i + (proc_rank - 1) * parallel_size], 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    }
}

template <typename T>
void Vector<T>::procs2master()
{
    if (proc_rank == 0)
    {
        for (int i = 0; i < parallel_size; i++)
        {
            for (int p = 1; p < proc_size; p++)
            {
                MPI_Recv(&datas[i + (p - 1) * parallel_size], 1, MPI_DOUBLE, p, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
        }
    }
    else
    {
        for (int i = 0; i < parallel_size; i++)
        {
            MPI_Send(&datas[i + (proc_rank - 1) * parallel_size], 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
        }
    }
}

template <typename T>
void Matrix<T>::allocate()
{
    datas = new T[row_size * col_size];
}

template <typename T>
void Matrix<T>::display()
{
    for (int i = 0; i < row_size; ++i)
    {
        for (int j = 0; j < col_size; ++j)
        {
            printf("%f ", static_cast<double>(datas[i * col_size + j]));
        }
        printf("\n");
    }
}

// Explicit instantiation for double
template class Vector<double>;
template class Matrix<double>;