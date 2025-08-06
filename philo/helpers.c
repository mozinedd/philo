/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 16:30:57 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/06 20:34:36 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	current_time()
{
	struct timeval	val;

	if (gettimeofday(&val, NULL) == -1)
		return(perror("error in getime of day"), 1);
	return ((val.tv_sec * 1000) + (val.tv_usec / 1000));
}

int	is_simulation_running(t_philo_config *conf)
{
	int	result;
	pthread_mutex_lock(&conf->die_mtx);
	result = conf->sumulation_running; // 1 sumilation still running : 0 sumilation ended
	pthread_mutex_unlock(&conf->die_mtx);
	return result;
}

int	ft_usleep(int number_of_ms, t_philo_config *conf) // 60 ms
{
	int curr_times = current_time(); /// 10 ms
	while ((current_time() - curr_times) < number_of_ms)
	{
		if (!is_simulation_running(conf))
			return (0);
		usleep(100);
	}
	return (0);
}

void special_print(t_philo *philo, const char* my_msg)
{
	if (!is_simulation_running(philo->philo_config))
		return ;
	pthread_mutex_lock(&philo->philo_config->print_mtx);
	if (ft_strcmp(my_msg, "died") == 0)
	{
		printf("%ld %d %s\n", (current_time() - philo->philo_config->start_time), philo->id_philo, my_msg);
		pthread_mutex_lock(&philo->philo_config->die_mtx);
		philo->philo_config->sumulation_running = 0;
		pthread_mutex_unlock(&philo->philo_config->die_mtx);
		pthread_mutex_unlock(&philo->philo_config->print_mtx);
		return ;
	}
	/// still  need some philo->philo_configiguration
	if (is_simulation_running(philo->philo_config))
		printf("%ld %d %s\n", (current_time() - philo->philo_config->start_time), philo->id_philo, my_msg);
	pthread_mutex_unlock(&philo->philo_config->print_mtx);
}
