class Program
{
    static void Main(string[] args)
    {
        Console.Write("Введите первое число:");
        float first = Convert.ToSingle(Console.ReadLine());
        Console.Write("Введите второе число:");
        float second = Convert.ToSingle(Console.ReadLine());

        Father father = new Father(0);
        Son son = new Son(first, second);
        Console.WriteLine($"Результат:{son.Variable}");
        Console.WriteLine("Значение первого поля дочернего класса:{0}", son.FirstVar);
        Console.WriteLine("Значение второго поля дочернего класса:{0}", son.SecondVar);
        Console.WriteLine("Значение поля базового класса:{0}", father.Variable);
        Console.ReadKey();
    }
}

class Father
{
    float resultVar;
    public float Variable
    {
        get { return resultVar; }
    }
    public Father(float result)
    {
        resultVar = result;
    }
}

class Son : Father
{
    float firstVar;
    public float FirstVar
    { get { return firstVar; } }
    float secondVar;
    public float SecondVar
    { get { return secondVar; } }
    public Son(float first, float second) : base(first * second)
    {
        firstVar = first;
        secondVar = second;
    }
}
