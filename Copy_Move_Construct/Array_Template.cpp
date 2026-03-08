
#include <iostream>
#include<time.h>
#include "TemplateArray.h"
#include "myString.h"
#include "Product.h"
using namespace std;



void main()
{
	srand(time(NULL));

	Array<int> obj1;
	//obj1.Output();
	cout << obj1[0] << endl;   ////T& Array<T>::operator[](int index) 
	obj1[0] = 2;
	cout << obj1[0] << endl;

    int size = 5;
    Array<int> arr(size);
    Array<int> arr1(size);
    Array<int> arr2(size);
    cout << "Default array #0:\n";
    cout << arr;
    cout << "Array #1:\n";
    cout << arr1;
    cout << "Array #2:\n";
    cout << arr2;
    arr = move(arr1);
    cout << "Operator= move (arr=arr1)" << endl;
    cout << "arr: " << arr;
    cout << "Copy(arr3=arr2): ";
    Array arr3(arr2);
    cout << arr3;
    arr3.DellIndex(1);
    cout << "DellIndex: ";
    cout << arr3;
    arr3.AddIndex(47,2);
    cout << "AddIndex: ";
    cout << arr3;
    arr3.DellLast();
    cout << "DellLast: ";
    cout << arr3;
    arr3.AddLast(33);
    cout << "AddLast: ";
    cout << arr3;
    //Array <Product> name;



	///// 2)  ДЗ создайте класс товар Product и создайте массив продуктов 
	// Array<Product>  додати новий продукт в масив, видалити продукт ....

	system("pause");
}

