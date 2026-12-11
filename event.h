/* Автор: Плахута А.А. , бТИИ-262 */

#ifndef _EVENT_H
#define _EVENT_H

/*
 * Описание структуры события маршрутизатора и функций разбора/проверки дубликатов:
 * event_parse - разбирает строку формата "час:минута node packets drops"
 * event_is_duplicate - проверяет совпадение по узлу и значению в пределах 10 минут
 */

#define EVENT_NODE_MAX 32
#define EVENT_DUP_WINDOW_MIN 10
#define EVENT_MINUTES_IN_DAY 1440
#define EVENT_MINUTES_IN_HOUR 60
#define EVENT_HOURS_IN_DAY 24

typedef struct Event {
	int h;                        /* час события */
	int m;                        /* минута события */
	char node[EVENT_NODE_MAX];    /* имя узла маршрутизатора */
	long packets;                 /* количество переданных пакетов */
	long drops;                   /* количество отброшенных пакетов */
} Event;

int event_parse(const char *pline, Event *pevent);
int event_is_duplicate(const Event *pevent, const Event *pbuffer, int count);

#endif