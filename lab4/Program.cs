namespace Lab4;

class Program
{
    public static void Main(string[] args)
    {
        var test = new Set([1, 2, 3, 4]);
        var test2 = new Set([1, 2, 53, 54]);

        Console.WriteLine(test.IndexOf(2));
        test.Add(8);
        (test + test2).ShowSet();
        (test++).ShowSet();
        (test * test2).ShowSet();
        (test / test2).ShowSet();
        Console.WriteLine(test > test2);
        Console.WriteLine(test < test2);
        test[0] = 228;
        test.ShowSet();
        (test++).ShowSet();
    }
}

public class Set
{
    private int[] elements;
    private int count;

    public int this[int index]
    {
        get => elements[index];
        set => elements[index] = value;
    }

    public int[] getElements() => elements;
    public int getCount() => count;

    public Set()
    {
        Console.Write("Enter number of elements:");
        count = Convert.ToInt32(Console.ReadLine());
        Fill();
    }

    public Set(int[] elements)
    {
        count = elements.Length;
        this.elements = elements;
    }

    public void Fill()
    {
        elements = new int[count];
        Console.Write("Enter the elements of the set with a space:");
        string[] input = Console.ReadLine().Split(' ');
        for (int i = 0; i < input.Length; i++)
        {
            elements[i] = Convert.ToInt32(input[i]);
        }
    }

    public void ShowSet()
    {
        foreach (var item in elements)
        {
            Console.Write(item + " ");
        }
        Console.WriteLine();
    }

    public int IndexOf(int value)
    {
        for (int i = 0; i < elements.Length; i++)
        {
            if (elements[i] == value) return i;
        }
        return -1;
    }

    public void Add(int newElement)
    {
        Array.Resize(ref elements, elements.Length + 1);
        elements[elements.Length - 1] = newElement;
        count++;
    }

    public static Set operator ++(Set set)
    {
        int[] tmp = new int[set.getCount()];
        for (int i = 0; i < set.getCount(); i++)
        {
            tmp[i] = set.getElements()[i] + 1;
        }
        return new Set(tmp);
    }

    public static Set operator +(Set set1, Set set2)
    {
        int[] arr = set1.elements.Union(set2.elements).ToArray();
        return new Set(arr);
    }

    public static Set operator *(Set set1, Set set2)
    {
        int[] arr = set1.elements.Intersect(set2.elements).ToArray();
        return new Set(arr);
    }

    public static Set operator /(Set set1, Set set2)
    {
        int[] arr = set1.elements.Except(set2.elements).ToArray();
        return new Set(arr);
    }

    public static bool operator <(Set set1, Set set2) => set1.elements.Length < set2.elements.Length;
    public static bool operator >(Set set1, Set set2) => set1.elements.Length > set2.elements.Length;
}
