namespace LAB3;

class Program
{
    public static void Main(string[] args)
    {
        Task2();
    }

    public static void Task1()
    {
        string inputPath = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "input.txt");
        string text = File.ReadAllText(inputPath);
        string[] sentences = text.Split(".");
        for (int i = 0; i < sentences.Length - 1; i++)
        {
            sentences[i] = sentences[i].Replace("\n", "");
            sentences[i] = sentences[i].Trim();
        }
        for (int i = 0; i < sentences.Length - 1; i++)
        {
            int tmp = sentences[i].Split(' ').Length;
            Console.WriteLine("{0}. {1} ", sentences[i], tmp.ToString());
        }
    }

    public static void Task2()
    {
        string studentsPath = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "students.txt");
        string outputPath = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "output.txt");

        string text = File.ReadAllText(studentsPath).ToLower().Trim();
        string[] input = text.Split("\n");

        Console.Write("Enter student's last name:");
        string lastName = Console.ReadLine().Trim().ToLower();

        Dictionary<string, int> subjects = new Dictionary<string, int>();
        Dictionary<string, int> subjectCounters = new Dictionary<string, int>();
        Dictionary<string, int> averageScore = new Dictionary<string, int>();

        foreach (var item in input)
        {
            if (item.Contains(lastName))
            {
                Console.WriteLine(item);
            }
        }

        foreach (var item in input)
        {
            string[] tmp = item.Split(' ');
            if (tmp.Length < 3) continue;

            string subject = tmp[1];
            int score = Convert.ToInt32(tmp[2]);

            if (!subjects.ContainsKey(subject))
            {
                subjects.Add(subject, score);
                subjectCounters.Add(subject, 1);
            }
            else
            {
                subjects[subject] += score;
                subjectCounters[subject]++;
            }
        }

        Console.WriteLine("-----------------------------");

        foreach (var item in subjects)
        {
            averageScore.Add(item.Key, subjects[item.Key] / subjectCounters[item.Key]);
        }

        using (StreamWriter outputFile = new StreamWriter(outputPath))
        {
            foreach (var item in averageScore)
                outputFile.WriteLine("" + item.Key + " : " + item.Value);
        }
    }
}
