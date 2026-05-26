/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brimarti <brimarti@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 16:12:16 by brimarti          #+#    #+#             */
/*   Updated: 2026/05/26 by brimarti                 ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static size_t	count_words(char const *s, char c)
{
	size_t	count;
	int		inside_word;

	count = 0;
	inside_word = 0;
	while (*s)
	{
		if (*s == c)
			inside_word = 0;
		else if (!inside_word)
		{
			inside_word = 1;
			count++;
		}
		s++;
	}
	return (count);
}

static size_t	word_len(char const *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != c)
		len++;
	return (len);
}

static void	free_split(char **split, size_t words)
{
	while (words > 0)
	{
		words--;
		free(split[words]);
	}
	free(split);
}

static char	*copy_word(char const *s, size_t len)
{
	char	*word;
	size_t	i;

	word = malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = s[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	size_t	i;
	size_t	len;

	if (!s)
		return (NULL);
	split = malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (!split)
		return (NULL);
	i = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
		{
			len = word_len(s, c);
			split[i++] = copy_word(s, len);
			if (!split[i - 1])
				return (free_split(split, i - 1), NULL);
			s += len;
		}
	}
	split[i] = NULL;
	return (split);
}
