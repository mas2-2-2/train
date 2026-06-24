#ifndef DBCONNECTION_H
#define DBCONNECTION_H

#include <QtSql>
#include <QSettings>

class dbConnection
{
	public:
		dbConnection();
		~dbConnection();

		void makeAndOpenDBConnection();
		void closeDBConnection();

	private:
		QSqlDatabase *localConn;
		QSqlDatabase *remoteConn;
};

#endif // DBCONNECTION_H
