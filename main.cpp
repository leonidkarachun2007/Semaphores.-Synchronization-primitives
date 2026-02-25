#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <string>
using namespace std;
class Car{
  string model;
  string number;
  string color;
public:
  Car() {};
  Car(string m, string n, string c)
  {
    model = m;
    number = n;
    color = c;
  }
  string GetModel() const
  {
    return model;
  }
  string GetNumber() const
  {
    return number;
  }
  string GetColor() const
  {
    return color;
  }
};
std::counting_semaphore<3> parking(3);
void Park(Car car)
{
  using namespace std::chrono;
  cout << "Машина " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " Остановился и пытается припарковаться...\n";
  parking.acquire();
  cout << "Машина " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " Припаркованный.\n";
  std::this_thread::sleep_for(seconds(2));
  cout << "Машина " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " Покинула парковку.\n";
  parking.release();
}
int main()
{
  setlocale(0, "ru");
  vector<thread> Cars;
  vector<Car> car;
  car.push_back(Car("Mclaren", "BH9999AH", "Черный"));
  car.push_back(Car("Mercedes", "BH4323HH", "Белый"));
  car.push_back(Car("Bugatti", "BH3333RR", "Красный"));
  car.push_back(Car("Rolls-Royce", "BH2332ED", "Серый"));
  car.push_back(Car("Land Rover", "BH43324JK", "Коричневый"));
  for (int i = 0; i < 5; ++i)
  {
    Cars.emplace_back(Park, car[i]);
  }
  for (auto& t : Cars)t.join();
  cout << "Парковка свободна" << endl;
  return 0;
}