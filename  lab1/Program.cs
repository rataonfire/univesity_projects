namespace Lab1
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Task1();
            Task2_1();
            Task3();
        }

        static void Task1()
        {
            Console.WriteLine("TASK 1:");
            Console.WriteLine("--------------");
            Console.WriteLine("Enter alpha:");
            double alpha = Convert.ToInt32(Console.ReadLine());
            double z1 = (Math.Sin(2 * alpha) + Math.Sin(5 * alpha) - Math.Sin(3 * alpha))
                      / (Math.Cos(alpha) - Math.Cos(3 * alpha) + Math.Cos(5 * alpha));
            double result = double.Round(z1, 3, MidpointRounding.AwayFromZero);
            Console.WriteLine("Result = {0}", result);
        }

        static void Task2()
        {
            Console.WriteLine("TASK 2:");
            Console.WriteLine("--------------");
            int a, b, x;
            Console.WriteLine("Enter number a:");
            a = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine("Enter number b:");
            b = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine("Enter number x:");
            x = Convert.ToInt32(Console.ReadLine());
            if (3 * Math.Pow(b, 2) > a)
            {
                double y = Math.Exp(Math.Sin(x)) + b;
                Console.WriteLine("Result = {0}", y);
            }
            else
            {
                Console.WriteLine("Condition not met. 3*(b^2) <= a");
            }
        }

        static void Task2_1()
        {
            Console.WriteLine("TASK 2:");
            Console.WriteLine("--------------");
            int a, b, x;
            Console.WriteLine("Enter number a:");
            a = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine("Enter number b:");
            b = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine("Enter number x:");
            x = Convert.ToInt32(Console.ReadLine());
            Console.WriteLine("Result: " + Convert.ToString(
                3 * Math.Pow(b, 2) > a
                    ? (object)(Math.Exp(Math.Sin(x)) + b)
                    : "Condition not met. 3*(b^2) <= a"));
        }

        static void Task3()
        {
            Console.WriteLine("Enter the year:");
            int year = int.Parse(Console.ReadLine());
            const int firstYear = 1996;
            int element = ((year - firstYear) % 12 + 12) % 12;
            string[] animals =
            {
                "Rat(Крыса)", "Ox(Бык)", "Tiger(Тигр)", "Hare(Заяц)",
                "Dragon(Дракон)", "Snake(Змея)", "Horse(Лошадь)", "Sheep(Овца)",
                "Monkey(Обезьяна)", "Rooster(Петух)", "Dog(Собака)", "Boar(Кабан)"
            };
            Console.WriteLine("Your animal is " + animals[element]);
            Console.WriteLine("Your Year is {0}", year);
        }
    }
}
