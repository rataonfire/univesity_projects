using System;
using System.Threading;

namespace Exam
{
    class Program
    {
        static void Main(string[] args)
        {
            Thread firstThread = new Thread(Work);
            Thread secondThread = new Thread(DoNothing);
            Generator generator = new Generator();
            Subscriber subscriber = new Subscriber(generator);
            firstThread.Start();
            Thread.Sleep(1600);
            if (firstThread.IsAlive == false)
            {
                generator.EventGeneration();
            }
            secondThread.Start();
            Thread.Sleep(500);
            Console.ReadKey();
        }

        static void Work()
        {
            for (int i = 1; i < 6; i++)
            {
                Console.WriteLine("Я работаю");
                Thread.Sleep(300);
            }
        }

        static void DoNothing()
        {
            Thread.Sleep(500);
            Console.WriteLine("Работу завершил");
        }
    }

    class Generator
    {
        public delegate void EventHandler(object sender, EventArgs args);
        public event EventHandler OnEventHandler;
        public void EventGeneration()
        {
            EventArgs args = new EventArgs();
            if (OnEventHandler != null)
            {
                OnEventHandler(this, args);
            }
        }
    }

    class Subscriber
    {
        public void Obrabotka(object sender, EventArgs args)
        {
            Console.WriteLine("Я завершил работу");
        }
        public Subscriber(Generator generator)
        {
            generator.OnEventHandler += new Generator.EventHandler(Obrabotka);
        }
    }
}
