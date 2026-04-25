namespace Lab2;

class Program
{
    public static void Main(string[] args)
    {
        Task3();
    }

    public static void Task1()
    {
        Console.Write("Enter array size:");
        int size = Convert.ToInt32(Console.ReadLine());
        float[] array = new float[size];
        float maxValue = float.MinValue;
        int lastPositive = -1;
        Console.WriteLine("Enter array elements:");
        for (int i = 0; i < size; i++)
        {
            Console.Write("{0} element:", i);
            array[i] = Convert.ToSingle(Console.ReadLine());
            if (array[i] >= 0)
            {
                lastPositive = i;
            }
        }
        float sum = 0;
        for (int i = 0; i < size; i++)
        {
            if (array[i] < 0 && array[i] > maxValue)
            {
                maxValue = array[i];
            }
            if (i <= lastPositive)
            {
                sum += array[i];
            }
        }
        Console.WriteLine("sum:{0}", sum);
        if (maxValue == float.MinValue)
        {
            Console.WriteLine("There is no negative values");
        }
        else
        {
            Console.WriteLine("max:{0}", maxValue);
        }
        Console.Write("array:[ ");
        foreach (var item in array)
        {
            Console.Write("{0} ", item);
        }
        Console.Write("]");
    }

    public static void Task2()
    {
        const int matrixSize = 8;
        int[,] matrix = new int[matrixSize, matrixSize];
        Random rng = new Random();
        int k = 0;

        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                matrix[i, j] = rng.Next(-10, 10);

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
                Console.Write(matrix[i, j] + "\t");
            Console.Write("\n");
        }

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (matrix[i, j] == matrix[j, i]) k++;
                else k = 0;
            }
            if (k == 8) Console.Write(i + 1 + " ");
        }

        if (k == 0)
        {
            Console.Write(" k corresponding to the condition is not found ");
        }
        else
        {
            Console.Write("k:{0}", k);
        }

        Console.WriteLine();
        Console.WriteLine("---------------------------------------------------------");

        int tempMemory = 0;
        for (int i = 0; i < matrixSize; i++)
        {
            tempMemory = matrix[0, i];
            matrix[0, i] = matrix[matrixSize - 1, i];
            matrix[matrixSize - 1, i] = tempMemory;
        }

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
                Console.Write(matrix[i, j] + "\t");
            Console.Write("\n");
        }
    }

    public static void Task3()
    {
        Random rand = new Random();
        int[][] arr = new int[5][];
        arr[0] = new int[5];
        arr[1] = new int[3];
        arr[2] = new int[8];
        arr[3] = new int[4];
        arr[4] = new int[6];

        for (int i = 0; i < arr.Length; i++)
        {
            int sum = 0;
            for (int k = 0; k < arr[i].Length; k++)
            {
                arr[i][k] = rand.Next(-500, 501);
                sum += arr[i][k];
                Console.Write(arr[i][k].ToString().PadLeft(5));
            }
            Console.Write(" | string sum: " + sum);
            Console.WriteLine();
        }
    }
}
