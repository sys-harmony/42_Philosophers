/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdosch <gdosch@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 11:09:12 by gdosch            #+#    #+#             */
/*   Updated: 2026/05/17 13:23:13 by gdosch           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	ft_abort(t_data *data)
{
	sem_post(data->stop_sem);
	exit(EXIT_FAILURE);
}

/* The philosopher's lock is held from the check to the death line: they
 * cannot start eating in between, then be declared dead. */
void	*ft_monitor(void *arg)
{
	t_philo	*philo;
	t_data	*d;
	long	current_time;

	philo = (t_philo *)arg;
	d = philo->data;
	while (1)
	{
		sem_wait(philo->lock_sem);
		current_time = ft_get_time(MS);
		if (current_time < 0)
			ft_abort(d);
		if (current_time - philo->last_meal_time >= d->time_to_die / 1e3)
		{
			ft_write_state(DIED, philo);
			ft_abort(d);
		}
		sem_post(philo->lock_sem);
		usleep(750);
	}
	return (NULL);
}
