/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdosch <gdosch@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 13:34:45 by gdosch            #+#    #+#             */
/*   Updated: 2026/05/17 12:21:18 by gdosch           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

/* Time to think lets the neighbours eat first. At an even table, a sleep as
 * long as a meal is enough for that: more would only use up the margin. */
static int	ft_parse_input(t_data *data, char *argv[])
{
	data->philo_nbr = ft_atol_s(argv[1]);
	data->time_to_die = ft_atol_s(argv[2]) * 1e3;
	data->time_to_eat = ft_atol_s(argv[3]) * 1e3;
	data->time_to_sleep = ft_atol_s(argv[4]) * 1e3;
	if (argv[5])
		data->max_meals = ft_atol_s(argv[5]);
	if (data->philo_nbr < 0 || data->time_to_die < 0 || data->time_to_eat < 0
		|| data->time_to_sleep < 0 || data->max_meals < 0)
		return (ft_error("philo_bonus: arguments must be "
				"positive integers or zero\n", 2));
	if (!argv[5])
		data->max_meals = -1;
	if (data->philo_nbr % 2 || data->time_to_sleep < data->time_to_eat)
		data->think_time = (data->time_to_die - data->time_to_eat
				- data->time_to_sleep) / 3;
	if (data->philo_nbr > 1000)
		return (ft_error("philo_bonus: too many philosophers\n", 2));
	if (!data->philo_nbr || !data->max_meals)
		return (ft_error("philo_bonus: simulation cannot proceed with "
				"zero philosophers or a maximum meal count of zero\n", 3));
	return (0);
}

/* At most n / 2 diners reach for the forks, each sure to get two: with more,
 * many hold one fork and wait for a second. Alone, one diner, to take the
 * only fork. */
static int	ft_sem_init(t_data *data)
{
	const int	single_philo = (data->philo_nbr == 1);
	const int	diners_nbr = data->philo_nbr / 2 + single_philo;

	data->forks_sem = ft_sem_open("/philo_forks", data->philo_nbr);
	data->diners_sem = ft_sem_open("/philo_diners", diners_nbr);
	data->write_sem = ft_sem_open("/philo_write", 1);
	data->done_sem = ft_sem_open("/philo_done", 0);
	data->stop_sem = ft_sem_open("/philo_stop", 0);
	if (data->forks_sem == SEM_FAILED
		|| data->diners_sem == SEM_FAILED
		|| data->write_sem == SEM_FAILED
		|| data->done_sem == SEM_FAILED
		|| data->stop_sem == SEM_FAILED)
	{
		ft_close_all_sems(0, data);
		return (ft_error("philo_bonus: sem_open failed\n", 1));
	}
	return (0);
}

static int	ft_philo_init(t_data *data)
{
	int		i;

	i = -1;
	while (++i < data->philo_nbr)
	{
		data->philo[i] = (t_philo){.id = i, .data = data};
		data->philo[i].lock_sem = ft_sem_open(ft_sem_name(i), 1);
		if (data->philo[i].lock_sem == SEM_FAILED)
		{
			ft_close_all_sems(i, data);
			return (ft_error("philo_bonus: sem_open failed\n", 1));
		}
	}
	return (0);
}

static int	ft_data_init(t_data *data)
{
	data->pid = malloc(sizeof(pid_t) * data->philo_nbr);
	data->philo = malloc(sizeof(t_philo) * data->philo_nbr);
	if (!data->pid || !data->philo)
		return (ft_error("philo_bonus: malloc failed\n", 1));
	if (ft_sem_init(data) || ft_philo_init(data))
		return (1);
	data->sem_init = 1;
	return (0);
}

int	main(int argc, char *argv[])
{
	t_data	data;
	int		exit_code;
	int		ret;

	if (argc < 5 || argc > 6)
		return (ft_error("Usage : ./philo_bonus number_of_philosophers "
				"time_to_die time_to_eat time_to_sleep "
				"[number_of_times_each_philosopher_must_eat]\n", 2));
	data = (t_data){0};
	exit_code = EXIT_SUCCESS;
	ret = ft_parse_input(&data, argv);
	if (ret == 2)
		exit_code = 2;
	else if (!ret)
	{
		if (ft_data_init(&data))
			exit_code = EXIT_FAILURE;
		else if (ft_sim(&data))
			exit_code = EXIT_FAILURE;
	}
	ft_cleanup(&data);
	return (exit_code);
}
