DROP TABLE IF EXISTS TypeMech;
CREATE TABLE TypeMech
(
	id			INTEGER PRIMARY KEY,
	name_rus	VARCHAR(30),
	name_eng	VARCHAR(30)
);

INSERT INTO TypeMech VALUES (0, 'Неопределенный механизм', 'Undefined mechanism');
INSERT INTO TypeMech VALUES (1, 'Мост', 'Bridge');
INSERT INTO TypeMech VALUES (2, 'Тележка', 'Trolley');
INSERT INTO TypeMech VALUES (3, 'ЗТВС', 'GFA');
INSERT INTO TypeMech VALUES (4, 'Поворот РШ', 'MM turning');
INSERT INTO TypeMech VALUES (5, 'Фиксатор', 'Locking device');
INSERT INTO TypeMech VALUES (6, 'ТШ', 'TVM movement');
INSERT INTO TypeMech VALUES (7, 'Поворот ТШ', 'TVM turning');
INSERT INTO TypeMech VALUES (8, 'ЗПС СУЗ', 'GAR');
INSERT INTO TypeMech VALUES (9, 'Подрыв', 'LDMMM');
INSERT INTO TypeMech VALUES (10, 'Все виды механизмов', 'All types of mechanisms');
INSERT INTO TypeMech VALUES (11, 'Датчики', 'Sensors');