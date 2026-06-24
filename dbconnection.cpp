#include "dbconnection.h"

dbConnection::dbConnection()
{

}

dbConnection::~dbConnection()
{

}

void dbConnection::makeAndOpenDBConnection()
{
	QString dbSettPath(QDir::currentPath() + QDir::separator() + QString("config") + QDir::separator() + QString("db_connection_settings.ini"));
	QSettings settLoader(dbSettPath, QSettings::IniFormat);

	localConn = new QSqlDatabase();
	remoteConn = new QSqlDatabase();

	settLoader.beginGroup("localConnection");
	*localConn = QSqlDatabase::addDatabase("QPSQL", "localDB");
	localConn->setHostName(settLoader.value("Address").toString());
	localConn->setDatabaseName(settLoader.value("DB_Name").toString());
	localConn->setUserName(settLoader.value("User").toString());
	localConn->setPassword(settLoader.value("Pass").toString());
	settLoader.endGroup();

	localConn->open();

	settLoader.beginGroup("remoteConnection");
	*remoteConn = QSqlDatabase::addDatabase("QPSQL", "remoteDB");
	remoteConn->setHostName(settLoader.value("Address").toString());
	remoteConn->setDatabaseName(settLoader.value("DB_Name").toString());
	remoteConn->setUserName(settLoader.value("User").toString());
	remoteConn->setPassword(settLoader.value("Pass").toString());

	remoteConn->open();
}

void dbConnection::closeDBConnection()
{
	QString localName = localConn->connectionName();
	QString remoteName = remoteConn->connectionName();
	localConn->close();
	remoteConn->close();
	delete localConn;
	delete remoteConn;
	QSqlDatabase::removeDatabase(localName);
	QSqlDatabase::removeDatabase(remoteName);
}
