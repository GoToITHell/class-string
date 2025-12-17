#include <iostream>
#include "String.cpp"

int main(){

    try
    {

    // test 1
    std::cout<<std::endl << "########## Тест конструкторов ##########" <<std::endl<< std::endl;
    String str1 = String();
    String str2 = String("This is str2");
    String str3 = String(str2);
    std::cout << "str1 (пустой): " << str1.getData() << "|| lenght: " << str1.getSize() << std::endl;
    std::cout << "str2 (со строкой): " << str2.getData() << "|| lenght: " << str2.getSize() << std::endl;
    std::cout << "str3 (копия str2): " << str3.getData() << "|| lenght: " << str3.getSize() << std::endl;

    String str4(std::move(str2));

    std::cout << "str4 (перемещение из s2): " << str4.getData() << "|| lenght: " << str4.getSize() << std::endl;
    std::cout << "str2 (после перемещения должна быть пустой): " << str2.getData() << "|| lenght: " << str2.getSize() << std::endl;
    
    // test 2
    std::cout<<std::endl <<"########## Тест операторов присваивания ##########" << std::endl<<std::endl;
    
    str4 = str3;
    std::cout << "str3 = str4: " << str3.getData()<< " = " << str4.getData()<< std::endl;
    

    String str5 = String();
    str5 = "This string is initialized with a literal";
    std::cout << "str5 (литерал): " << str5.getData() << "|| length: " <<str5.getSize()<< std::endl;
    
    // test 3
    std::cout <<std::endl << "########## Тест методов доступа ##########" << std::endl<<std::endl;
    std::cout << "str5.getSize(): " << str5.getSize() << std::endl;
    std::cout << "str5.empty(): " << ((str5.isEmpty()) ? "size == 0"  : "size != 0" ) << std::endl;
    std::cout << "str2.empty(): " << ((str2.isEmpty()) ? "size == 0"  : "size != 0") << std::endl;
    
    // test 4
    std::cout <<std::endl<<"########## Тест оператора индексаци ##########" << std::endl<<std::endl;
    std::cout << "str5[0]: " << str5[0] << std::endl;
    std::cout << "str5[1]: " << str5[1] << std::endl;
    std::cout << "str5[str5.getSize()-1]: "<< str5[str5.getSize()-1] << std::endl;

    
    str5[0] = 'Q';
    std::cout << "После str5[0] = 'Q': " << str5.getData()  << std::endl;

    const String str6 = String("This is const string");
    std::cout << "str6[0] (const): '" << str6[0] << std::endl;
    
    // test 5
    std::cout <<std::endl<< "########## Тест swap ##########" << std::endl<<std::endl;
    str1 = "Fist string ";
    str2 = "Second string";

    std::cout << "До swap: str1 = " << str1.getData() <<", length = "<<str1.getSize()<< "; str2 = " << str2.getData()<<", length = "<<str2.getSize() << std::endl;    
    str1.swap(str2);
    std::cout << "После swap: str1 = " << str1.getData() <<", length = "<<str1.getSize()<< "; str2 = " << str2.getData()<<", length = "<<str2.getSize() << std::endl;

    // test 6
    std::cout<<std::endl<<"########## Тест конкатенации ##########"<<std::endl<<std::endl;
    str3 = str2 + str1;
    std::cout<<"Оперпция (+) ссозданием нового объекта: str2 + str1 = "<<str3.getData()<<std::endl;
    str3 = str3 + str3;
    std::cout<<"Оперпция (+) str3 = str3 + str3 = "<<str3.getData()<<std::endl;

    std::cout<<"Операция (+=) с другой строкой: Изначальная строка: "<<str2.getData()<<"строка после конкатенации: ";
    str2+=str1;
    std::cout<<str2.getData()<<std::endl;

    const char* str7 = "This is literal!"; 
    std::cout<<"Операция (+=) с литералом: Изначальная строка: "<<str1.getData()<<" строка после конкатенации: ";
    str1+=str7;
    std::cout<<str1.getData()<<std::endl;   

    // test7
    std::cout<<std::endl<<"########## Тест операций сравнения ##########"<<std::endl<<std::endl;
    String str8 = String("qwerty");
    String str9 = String("qwerty");
    String str10 = String("Qwert");
    std::cout<<"str 8 = "<<str8.getData()<<" str9 =  "<< str9.getData()<<" str10 = "<<str10.getData()<<std::endl;
    std::cout<<"строки str8 и str9 "<<((str8 == str9) ? "равны" : "не равны")<<std::endl;
    std::cout<<"строки str8 и str10 "<<((str8 != str10) ? "не равны" : "равны")<<std::endl;
    std::cout<<"строка str8 "<<((str8 > str10) ? "больше" : "не больше")<<" строки str10"<<std::endl;
    std::cout<<"строка str9 "<<((str8 < str9) ? "больше" : "не больше")<<" строки str9"<<std::endl;
    std::cout<<"проверка сравнения с литералами. Литерал: Qwert Сравнение с str8 и str10. str8:"<< std::endl;
    std::cout<<((str8 == "Qwert") ? "равны" : "не равны")<<" str10: "<<((str10 == "Qwert") ? "равны" : "не равны");

    //test 8
    std::cout<<std::endl<<"########## Тест функции replace ##########"<<std::endl<<std::endl;
    std::cout<<"строка str 10 = "<<str10.getData()<<std::endl;
    String str11 = str10.replace('e', 'o');
    std::cout<<" str10.replace('e', 'o') = "<<str11.getData()<<std::endl;

}

    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return 0;
}