/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 17:28:44 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/06 22:28:10 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "philo.h"

void philo_eat(t_philo *philo)
{
	// pthread_mutex_lock(philo->right_fork);
	// special_print(philo, "has taken a fork");
	// pthread_mutex_lock(philo->left_fork);
	// special_print(philo, "has taken a fork");

	if (philo->id_philo % 2 == 0)
	{
		pthread_mutex_lock(philo->left_fork);
		special_print(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		special_print(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->right_fork);
		special_print(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		special_print(philo, "has taken a fork");
	}
	special_print(philo, "is eating");
	pthread_mutex_lock(&philo->philo_config->die_mtx);
	philo->time_last_mul = current_time();
	pthread_mutex_unlock(&philo->philo_config->die_mtx);
	ft_usleep(philo->philo_config->time_to_eat, philo->philo_config);
	pthread_mutex_lock(&philo->philo_config->die_mtx);
	philo->mules_eaten++;
	pthread_mutex_unlock(&philo->philo_config->die_mtx);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void philo_sleep(t_philo *philo)
{
	special_print(philo, "is sleeping");
	ft_usleep(philo->philo_config->time_to_sleep, philo->philo_config);
}

void philo_think(t_philo *philo)
{
	special_print(philo, "is thinking");
}

void	*philo_routine(void *arg)
{
	t_philo *philo;
	philo = (t_philo *)arg;
	if (philo->philo_config->num_philo == 1)
	{
		special_print(philo, "has taken a fork");
		ft_usleep(philo->philo_config->time_to_die, philo->philo_config);
		return (NULL);
	}
	if (philo->id_philo % 2 == 0)
		ft_usleep(philo->philo_config->time_to_eat / 2, philo->philo_config);
	while (is_simulation_running(philo->philo_config))
	{
		philo_eat(philo);
		philo_sleep(philo);
		philo_think(philo);
	}
	return (NULL);
}


