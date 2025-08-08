/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 17:22:52 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/08 18:44:40 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_arg(int ac, char **av, t_philo_config **philo_config)
{
	(*philo_config)->num_philo = ft_atoi(av[1]);
	(*philo_config)->time_to_die = ft_atoi(av[2]);
	(*philo_config)->time_to_eat = ft_atoi(av[3]);
	(*philo_config)->time_to_sleep = ft_atoi(av[4]);
	(*philo_config)->num_of_mult = -1;
	if (ac == 6)
		(*philo_config)->num_of_mult = ft_atoi(av[5]);
	(*philo_config)->sumulation_running = 1;
	(*philo_config)->start_time = current_time();
}

int	init_forks(t_philo_config **philo_config)
{
	int	i;
	int	k;

	i = 0;
	k = 0;
	while (i < (*philo_config)->num_philo)
	{
		if (pthread_mutex_init(&(*philo_config)->forks[i], NULL) != 0)
		{
			pthread_mutex_destroy(&(*philo_config)->die_mtx);
			pthread_mutex_destroy(&(*philo_config)->print_mtx);
			k = 0;
			while (k < i)
			{
				pthread_mutex_destroy(&(*philo_config)->forks[k]);
				k++;
			}
			return (-1);
		}
		i++;
	}
	return (1);
}

int	if_thread_failed(t_philo_config **philo_config, int j)
{
	int		k;
	t_philo	*philo;

	pthread_mutex_destroy(&(*philo_config)->die_mtx);
	pthread_mutex_destroy(&(*philo_config)->print_mtx);
	k = 0;
	while (k < (*philo_config)->num_philo)
	{
		pthread_mutex_destroy((*philo_config)->forks + k);
		k++;
	}
	k = 0;
	while (k < j)
	{
		philo = (*philo_config)->philosophers + k;
		pthread_join((philo)->thread, NULL);
		k++;
	}
	return (-1);
}

int	init_thread(t_philo_config **philo_config)
{
	t_philo	*philo;
	int		j;

	j = 0;
	philo = NULL;
	while (j < (*philo_config)->num_philo)
	{
		philo = (*philo_config)->philosophers + j;
		philo->philo_config = (*philo_config);
		philo->id_philo = j + 1;
		philo->time_last_mul = current_time();
		philo->right_fork = (*philo_config)->forks + j;
		philo->left_fork = (*philo_config)->forks
			+ ((j + 1) % (*philo_config)->num_philo);
		if (pthread_create(&philo->thread, NULL, philo_routine, philo) != 0)
		{
			if (if_thread_failed(philo_config, j) == -1)
				return (-1);
		}
		j++;
	}
	return (1);
}

int	allocate_fork(t_philo_config **philo_config)
{
	(*philo_config)->forks = malloc(sizeof(pthread_mutex_t)
			* (*philo_config)->num_philo);
	if (!(*philo_config)->forks)
		return (-1);
	memset((*philo_config)->forks, 0, sizeof(pthread_mutex_t)
		* (*philo_config)->num_philo);
	if (pthread_mutex_init(&(*philo_config)->die_mtx, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&(*philo_config)->print_mtx, NULL) != 0)
		return (-1);
	if (init_forks(philo_config) == -1)
		return (-1);
	(*philo_config)->philosophers = malloc(sizeof (t_philo)
			* (*philo_config)->num_philo);
	if (!(*philo_config)->philosophers)
		return (-1);
	memset((*philo_config)->philosophers, 0, sizeof(t_philo)
		* (*philo_config)->num_philo);
	if (init_thread(philo_config) != 1)
		return (-1);
	return (1);
}

int	init_monitor(t_philo_config *philo_config)
{
	int		k;
	t_philo	*philo;

	if (pthread_create(&philo_config->th_monitory, NULL,
			monitor, philo_config) != 0)
	{
		k = 0;
		while (k < philo_config->num_philo)
		{
			philo = philo_config->philosophers + k;
			pthread_join(philo->thread, NULL);
			k++;
		}
		return (-1);
	}
	return (1);
}

void	join_threads(t_philo_config *philo_config)
{
	t_philo		*philo;
	int			d;

	d = 0;
	while (d < philo_config->num_philo)
	{
		philo = philo_config->philosophers + d;
		pthread_join(philo->thread, NULL);
		d++;
	}
	pthread_join(philo_config->th_monitory, NULL);
}

void	free_all(t_philo_config *phi)
{
	int	i;

	i = 0;
	if (phi->forks)
	{
		while (i < phi->num_philo)
		{
			pthread_mutex_destroy(&phi->forks[i]);
			i++;
		}
		free(phi->forks);
	}
	if (phi->philosophers)
		free(phi->philosophers);
	pthread_mutex_destroy(&phi->die_mtx);
	pthread_mutex_destroy(&phi->print_mtx);
	free(phi);
}

void f()
{
	system("leaks philo");
}

int main(int ac, char **av)
{
	t_philo_config *philo_config;

	atexit(f);
	if (ac != 6 && ac != 5)
		return (printf("Invalid number of arguments\n"), -1);
	if (!check_arg_parse(ac, av))
		return (printf("Invalid argument\n"), 1);
	philo_config = malloc(sizeof(t_philo_config));
	if (!philo_config)
		return (free_all(philo_config), 1);
	memset(philo_config, 0, sizeof(t_philo_config));
	init_arg(ac, av, &philo_config);
	if (allocate_fork(&philo_config) == -1)
		return (printf("Error...!!"), free_all(philo_config), 1);
	if (init_monitor(philo_config) != 1)
		return (printf("Error...!!"), free_all(philo_config), 1);
	join_threads(philo_config);
	free_all(philo_config);
	return (1);
}
