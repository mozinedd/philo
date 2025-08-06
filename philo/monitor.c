/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 18:24:39 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/06 20:25:52 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void *monitor(void *arg)
{
	t_philo_config *conf;	
	conf = (t_philo_config *)arg;
	t_philo *philo;
	int i;
	int number_mult_for_etch_philo;

	/// currrent_time - last_time_eat > time_to_die
	/// mules_eatch : mini_meals

	while (is_simulation_running(conf))
	{
		number_mult_for_etch_philo = 0;
		i = 0;
		while (i < conf->num_philo)
		{
			philo = conf->philosophers + i;
			if ((current_time() - philo->time_last_mul) > conf->time_to_die)
			{
				special_print(philo, "died");
				break;
			}
			pthread_mutex_lock(&conf->die_mtx);
			if (conf->num_of_mult != -1 && philo->mules_eaten >= conf->num_of_mult)
				number_mult_for_etch_philo++;
			pthread_mutex_unlock(&conf->die_mtx);
			i++;
		}
		if (number_mult_for_etch_philo >= conf->num_of_mult)
		{
			pthread_mutex_lock(&conf->die_mtx);
			conf->sumulation_running = 0;
			pthread_mutex_unlock(&conf->die_mtx);
		}
		usleep(250);
	}
	return (NULL);
}
