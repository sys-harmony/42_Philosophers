/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sem_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdosch <gdosch@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 18:23:11 by gdosch            #+#    #+#             */
/*   Updated: 2026/05/17 14:49:17 by gdosch           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

char	*ft_sem_name(int id)
{
	static char	name[16] = "/philo_lock_000";

	name[12] = '0' + id / 100;
	name[13] = '0' + (id / 10) % 10;
	name[14] = '0' + id % 10;
	return (name);
}

/* Their names went as soon as they were open: closing them is enough. */
void	ft_close_all_sems(int n, t_data *data)
{
	sem_t	*sems[5];
	int		i;

	sems[0] = data->forks_sem;
	sems[1] = data->diners_sem;
	sems[2] = data->write_sem;
	sems[3] = data->done_sem;
	sems[4] = data->stop_sem;
	i = -1;
	while (++i < 5)
	{
		if (sems[i] && sems[i] != SEM_FAILED)
			sem_close(sems[i]);
	}
	i = -1;
	while (++i < n)
		sem_close(data->philo[i].lock_sem);
}

void	ft_sem_set(sem_t *sem, long *dest, long value)
{
	sem_wait(sem);
	*dest = value;
	sem_post(sem);
}

/* Unlinked as soon as it is open: the processes forked later share it all the
 * same, and no name is left in /dev/shm, even when the program is killed. */
sem_t	*ft_sem_open(const char *name, unsigned int value)
{
	sem_t	*sem;

	sem_unlink(name);
	sem = sem_open(name, O_CREAT, 0644, value);
	sem_unlink(name);
	return (sem);
}
