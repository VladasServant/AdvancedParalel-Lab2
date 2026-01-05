using System;
using System.Diagnostics;
using System.Threading;
using System.Threading.Tasks;

namespace ParallelSumProject
{
    class Program
    {
        static long[] globalData;
        static int currentLength;
        static Barrier syncBarrier;
        static bool workIsDone = false;

        static void Main(string[] args)
        {
            const int ARRAY_LENGTH = 20_000_000;
            const int MAX_VAL = 10;

            Console.WriteLine($"Array Size: {ARRAY_LENGTH}");

            long[] originalData = new long[ARRAY_LENGTH];
            Random rand = new Random();
            for (int i = 0; i < ARRAY_LENGTH; i++)
                originalData[i] = rand.Next(0, MAX_VAL + 1);

            long[] dataForPar = (long[])originalData.Clone();

            int workerCount = Environment.ProcessorCount;
            Console.WriteLine($"\n--- Running Barrier Version with {workerCount} Workers ---");

            Stopwatch sw = Stopwatch.StartNew();

            globalData = dataForPar;
            currentLength = ARRAY_LENGTH;
            workIsDone = false;

            syncBarrier = new Barrier(workerCount + 1);

            Task[] workers = new Task[workerCount];
            for (int i = 0; i < workerCount; i++)
            {
                int workerId = i;
                workers[i] = Task.Factory.StartNew(() => WorkerJob(workerId, workerCount), TaskCreationOptions.LongRunning);
            }

            while (currentLength > 1)
            {
                syncBarrier.SignalAndWait();
                // Тут воркери працюють, а менеджер просто чекає
                syncBarrier.SignalAndWait();

                currentLength = (currentLength + 1) / 2;
            }

            workIsDone = true;
            syncBarrier.RemoveParticipant();

            Task.WaitAll(workers);

            sw.Stop();

            Console.WriteLine($"Sum: {globalData[0]}");
            Console.WriteLine($"Time: {sw.Elapsed.TotalMilliseconds:F2} ms");

            Console.WriteLine("\nPress Enter...");
            Console.ReadLine();
        }

        static void WorkerJob(int id, int totalWorkers)
        {
            while (true)
            {
                try
                {
                    syncBarrier.SignalAndWait();
                }
                catch (BarrierPostPhaseException) { break; }

                if (workIsDone) break;

                int limit = currentLength / 2;
                for (int i = id; i < limit; i += totalWorkers)
                {
                    int pairIndex = currentLength - 1 - i;
                    globalData[i] += globalData[pairIndex];
                }

                try
                {
                    syncBarrier.SignalAndWait();
                }
                catch (BarrierPostPhaseException) { break; }
            }
        }
    }
}