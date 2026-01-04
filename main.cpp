#include <stdio.h>
#include <mpi.h>

#include "algebras.h"

int main(int argc, char **argv)
{
    int process_Rank, size_Of_Cluster;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &size_Of_Cluster);
    MPI_Comm_rank(MPI_COMM_WORLD, &process_Rank);

    //variables
    int N = 6;
    Vector<double> u(N, process_Rank, size_Of_Cluster);
    Vector<double> v(N, process_Rank, size_Of_Cluster);

    for (int r = 0; r < size_Of_Cluster; r++)
    {
        /* Only the process whose rank equals r performs its prints and actions.
           A barrier after each iteration ensures ordering: proc 0 runs first, then 1, etc. */
        if (process_Rank == r)
        {
            printf("Hello World from process %d of %d\n", process_Rank, size_Of_Cluster);
            fflush(stdout);

            if (process_Rank == 0)
            {
                for (int i = 0; i < v.size; i++)
                {
                    u.datas[i] = i * 1.0;
                    v.datas[i] = 1.0;
                }
                // Matrix example
                /*Matrix<double> m;
                m.row_size = 3;
                m.col_size = 4;
                m.proc_rank = process_Rank;
                m.proc_size = size_Of_Cluster;
                m.allocate();
                for (int i = 0; i < m.row_size; ++i) {
                    for (int j = 0; j < m.col_size; ++j) {
                        m.datas[i * m.col_size + j] = i * 10.0 + j;
                    }
                }
                printf("Matrix %dx%d created on process %d:\n", m.row_size, m.col_size, m.proc_rank);
                m.display();*/
                // Test sum(u, v)
                
                
            }

        }

        MPI_Barrier(MPI_COMM_WORLD);
    }

    Vector<double> w = sum(u, v);
    w.display();
    MPI_Finalize();
    return 0;
}