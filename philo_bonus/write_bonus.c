/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdosch <gdosch@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:14:30 by gdosch            #+#    #+#             */
/*   Updated: 2026/12/18 21:14:30 by gdosch           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static long	ft_elapsed_time(t_philo *philo)
{
	const long	current_time = ft_get_time(MS);

	if (current_time < 0)
		ft_abort(philo->data);
	return (current_time - philo->data->start_time);
}

static void	ft_write_state_debug(t_ps state, t_philo *philo)
{
	if (state == TAKING_FIRST_FORK)
		printf("%6ld | Philo No.%d (ID %d) has taken the 1st fork\n",
			ft_elapsed_time(philo), philo->id + 1, philo->id);
	else if (state == TAKING_SECOND_FORK_AND_EATING)
		printf("%6ld | Philo No.%d (ID %d) has taken the 2nd fork\n"
			"%6ld | Philo No.%d (ID %d) is eating meal No.%ld\n",
			ft_elapsed_time(philo), philo->id + 1, philo->id,
			ft_elapsed_time(philo), philo->id + 1, philo->id,
			philo->meal_ct + 1);
	else if (state == SLEEPING)
		printf("%6ld | Philo No.%d (ID %d) is sleeping\n",
			ft_elapsed_time(philo), philo->id + 1, philo->id);
	else if (state == THINKING)
		printf("%6ld | Philo No.%d (ID %d) is thinking\n",
			ft_elapsed_time(philo), philo->id + 1, philo->id);
	else if (state == DIED)
		printf("%6ld | Philo No.%d (ID %d) died\n",
			ft_elapsed_time(philo), philo->id + 1, philo->id);
}

static int	ft_put_nbr(char *buf, long n)
{
	char	digits[20];
	int		len;
	int		i;

	i = 0;
	while (i == 0 || n > 0)
	{
		digits[i++] = '0' + n % 10;
		n /= 10;
	}
	len = 0;
	while (i > 0)
		buf[len++] = digits[--i];
	return (len);
}

static int	ft_put_line(char *buf, long time, int id, t_ps state)
{
	const char	*msg;
	int			len;

	msg = "has taken a fork";
	if (state == TAKING_SECOND_FORK_AND_EATING)
		msg = "is eating";
	else if (state == SLEEPING)
		msg = "is sleeping";
	else if (state == THINKING)
		msg = "is thinking";
	else if (state == DIED)
		msg = "died";
	len = ft_put_nbr(buf, time);
	buf[len++] = ' ';
	len += ft_put_nbr(buf + len, id);
	buf[len++] = ' ';
	while (*msg)
		buf[len++] = *msg++;
	buf[len++] = '\n';
	return (len);
}

/* One write per change of state, both lines when a meal starts: a process
 * killed loses nothing that printf still held, and the two lines share one
 * timestamp. */
void	ft_write_state(t_ps state, t_philo *philo)
{
	char	buf[128];
	long	time;
	int		len;

	sem_wait(philo->data->write_sem);
	if (DEBUG_MODE)
		ft_write_state_debug(state, philo);
	else
	{
		time = ft_elapsed_time(philo);
		len = 0;
		if (state == TAKING_SECOND_FORK_AND_EATING)
			len = ft_put_line(buf, time, philo->id + 1, TAKING_FIRST_FORK);
		len += ft_put_line(buf + len, time, philo->id + 1, state);
		write(STDOUT_FILENO, buf, len);
	}
	if (state != DIED)
		sem_post(philo->data->write_sem);
}
