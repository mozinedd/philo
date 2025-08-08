/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 16:03:58 by mozinedd          #+#    #+#             */
/*   Updated: 2025/08/08 18:27:38 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <limits.h>
# include <pthread.h>
# include <string.h>
# include <stdlib.h>
# include <stdio.h>
# include <sys/time.h>

typedef struct s_philo t_philo;

typedef struct s_philo_config
{
	long				num_philo;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	long				num_of_mult;
	long				start_time;
	int 				sumulation_running;
	pthread_mutex_t *forks;
	pthread_mutex_t print_mtx;
	pthread_mutex_t	die_mtx;
	pthread_t 		th_monitory;
	t_philo 		*philosophers;
	
}	t_philo_config;

struct s_philo
{
	int					id_philo;
	long				time_last_mul;
	int					mules_eaten;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_t		thread;
	t_philo_config	*philo_config;
};

int		check_arg_parse(int ac, char **av);
long	ft_atoi(const char *str);
long	current_time();
int		is_simulation_running(t_philo_config *conf);
int		ft_usleep(int number_of_ms, t_philo_config *conf);
int		ft_strcmp(const char *s1, const char *s2);
void	special_print(t_philo *philo, const char* my_msg);
void	*monitor(void *arg);
void	*philo_routine(void *arg);

#endif