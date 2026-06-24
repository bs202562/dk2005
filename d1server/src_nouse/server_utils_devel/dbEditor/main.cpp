#include <qapplication.h>
#include "MainWindow.h"

int main(int argc, char** argv)
{
	QApplication app(argc, argv);

	MainWindow* pMainWindow = new MainWindow();
	app.setMainWidget(pMainWindow);
	pMainWindow->show();

	app.connect(&app, SIGNAL(lastWindowClosed()), &app, SLOT(quit()));
	int result = app.exec();
	delete pMainWindow;
	return result;
}
