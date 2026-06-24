DROP TABLE IF EXISTS TypeConst;
CREATE TABLE TypeConst
(
	id			INTEGER PRIMARY KEY,
	name_rus	VARCHAR(25),
	name_eng	VARCHAR(25)
);

INSERT INTO TypeConst VALUES (0, 'Неопределенный тип', 'Undefined type');
INSERT INTO TypeConst VALUES (1, 'Уровень (мм)', 'Level (mm)');
INSERT INTO TypeConst VALUES (2, 'Скорость (мм/мин)', 'Speed (mm/min)');
INSERT INTO TypeConst VALUES (3, 'Ускорение (м/с^2)', 'Acceleration (m/sec^2)');
INSERT INTO TypeConst VALUES (4, 'Усилие (кг)', 'Force (kg)');
INSERT INTO TypeConst VALUES (5, 'Время (мин)', 'Time (min)');