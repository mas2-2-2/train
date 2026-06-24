DROP TABLE IF EXISTS constant;
CREATE TABLE constant
(
	id			INTEGER PRIMARY KEY,
	name_rus	VARCHAR(100),
	name_eng	VARCHAR(100),
	machtype	INTEGER REFERENCES TypeMech(id),
	datatype	INTEGER REFERENCES TypeConst(id),
	val			REAL,
	pdelta		REAL,
	mdelta		REAL,
	downlimit	REAL,
	uplimit		REAL,
	editable	BOOLEAN
);

INSERT INTO constant VALUES (1, 'Ускорение моста', 'Bridged acceleration', 1, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (2, 'Ускорение тележки', 'Trolley acceleration', 2, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (3, 'Ускорение ЗТВС', 'GFA acceleration', 3, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (4, 'Ускорение ЗПС СУЗ', 'GAR acceleration', 8, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (5, 'Ускорение поворота РШ', 'MM turning acceleration', 4, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (6, 'Ускорение ТШ', 'TVM movement acceleration', 6, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (7, 'Ускорение поворота ТШ', 'TVM turning acceleration', 7, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (8, 'Ускорение подрыва 1', 'LDMMM1 acceleration', 9, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (9, 'Ускорение подрыва 2', 'LDMMM2 acceleration', 9, 3, 0.1, 0, 0, 0, 0, TRUE);
INSERT INTO constant VALUES (10, 'Коэффициент пересчёта ускорения', 'Acceleration conversion coefficient', 10, 3, 0.5, 0, 0, 0, 0, TRUE);