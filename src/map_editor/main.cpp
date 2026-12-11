#include "core/Editor.h"


int main(int argc, char* argv[])
{

    // Quando ti piace separare troppo il codice:
    nothing_editor::Editor e;


    if (e.Init())
    {

        e.Run();
        e.Shutdown();

    }
    else
    {

        system("pause");

    }
    

    return 0;

}