/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 18:24:39 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/08 18:22:50 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	monitor_work(t_philo_config *conf, 	int *nb_philos_ate)
{
	t_philo *philo;
	int i;
	long diff;
	
	i = 0;
	while (i < conf->num_philo)
	{
		philo = conf->philosophers + i;
		pthread_mutex_lock(&philo->philo_config->die_mtx);
		diff = current_time() - philo->time_last_mul;
		pthread_mutex_unlock(&philo->philo_config->die_mtx);
		if (diff > conf->time_to_die)
		{
			special_print(philo, "died");
			return (-1);
		}
		pthread_mutex_lock(&conf->die_mtx);
		if (conf->num_of_mult != -1 && philo->mules_eaten >= conf->num_of_mult)
			(*nb_philos_ate)++;
		pthread_mutex_unlock(&conf->die_mtx);
		i++;
	}
	return (1);
}

void	*monitor(void *arg)
{
	t_philo_config	*conf;
	int	nb_philos_ate;

	conf = (t_philo_config *)arg;
	while (is_simulation_running(conf))
	{
		nb_philos_ate = 0;
		if (monitor_work(conf, &nb_philos_ate) == -1)
			break;
		if (nb_philos_ate == conf->num_philo)
		{
			pthread_mutex_lock(&conf->die_mtx);
			conf->sumulation_running = 0;
			pthread_mutex_unlock(&conf->die_mtx);
		}
		usleep(250);
	}
	return (NULL);
}
