#include <iostream>

static void print(int* arr, int logical_size, int actual_size)
{
    std::cout << "dynamic masive: ";

    for (int i = 0; i < actual_size; i++)
    {
        if (i < logical_size)
            std::cout << arr[i] << " ";
        else
            std::cout << "_ ";
    }

    std::cout << std::endl;
}

static int* remove_head(int* arr, int& logical_size, int& actual_size)
{
    if (logical_size == 0)
    {
        std::cout << "the first element cannot be removed because the array is empty" << std::endl;
        return arr;
    }

    int new_logical_size = logical_size - 1;

    if (new_logical_size <= actual_size / 3)
    {
        int new_actual_size = actual_size / 3;

        if (new_actual_size < new_logical_size)
            new_actual_size = new_logical_size;

        int* new_arr = new int[new_actual_size];

        for (int i = 0; i < new_logical_size; i++)
            new_arr[i] = arr[i + 1];

        delete[] arr;

        logical_size = new_logical_size;
        actual_size = new_actual_size;

        return new_arr;
    }
    else
    {
        for (int i = 0; i < logical_size - 1; i++)
            arr[i] = arr[i + 1];

        logical_size--;
        return arr;
    }
}

int main()
{
    int actual_size, logical_size;

    std::cout << "enter the actual size of the array: ";
    std::cin >> actual_size;

    while (true)
    {
        std::cout << "enter the logical size of the array: ";
        std::cin >> logical_size;

        if (logical_size <= actual_size)
            break;

        std::cout << "error! the logical size of the array cannot exceed the actual size" << std::endl;
    }

    int* arr = new int[actual_size];

    for (int i = 0; i < logical_size; i++)
    {
        std::cout << "enter arr[" << i << "]: ";
        std::cin >> arr[i];
    }

    print(arr, logical_size, actual_size);

    std::string answer;

    while (logical_size > 0)
    {
        std::cout << "enter first element? (yes/no): ";
        std::cin >> answer;

        if (answer == "yes")
        {
            arr = remove_head(arr, logical_size, actual_size);

            if (logical_size > 0)
                print(arr, logical_size, actual_size);
            else
            {
                std::cout << "the array is empty" << std::endl;
                break;
            }
        }
        else if (answer == "no")
        {
            std::cout << "thanks! your dynamic massive: ";
            print(arr, logical_size, actual_size);
            break;
        }
        else
            std::cout << "please enter yes or no" << std::endl;
    }

    delete[] arr;

    return 0;
}