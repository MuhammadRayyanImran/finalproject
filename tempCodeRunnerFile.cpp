#include <iostream>
using namespace std;

int main()
{
    int n;
    if (!(cin >> n) || n < 1)
    {
        return 0;
    }

    for (int row = 1; row <= n; ++row)
    {
        for (int column = 0; column < row; ++column)
        {
            if (column > 0)
            {
                cout << ' ';
            }
            cout << (column % 2 == 0 ? 1 : 0);
        }
        cout << endl;
    }
    return 0;
}