'use strict';

const form = document.querySelector('#search-form');
const input = form.querySelector('input[name="query"]');
const message = document.querySelector('#results-message');
const results = document.querySelector('#search-results');
const query = new URLSearchParams(window.location.search).get('query')?.trim() ?? '';

input.value = query;
if (query) {
  message.textContent = '検索中…';
  fetch('search-index.json')
    .then((response) => {
      if (!response.ok) throw new Error('Search index unavailable');
      return response.json();
    })
    .then((entries) => {
      const words = query.toLowerCase().split(/\s+/);
      const score = (name) => {
        if (name === query.toLowerCase()) return 0;
        return name.startsWith(words[0]) ? 1 : 2;
      };
      const matches = entries.filter(([symbol, label, href]) => {
        const haystack = (symbol + ' ' + label + ' ' + href).toLowerCase();
        return words.every((word) => haystack.includes(word));
      });
      matches.sort((a, b) => score(a[0].toLowerCase()) - score(b[0].toLowerCase()));
      const limit = 100;
      if (!matches.length) {
        message.textContent = '該当する項目がありません。';
        return;
      }
      message.textContent = matches.length > limit
        ? matches.length + ' 件のうち最初の ' + limit + ' 件'
        : matches.length + ' 件';
      for (const [symbol, label, href] of matches.slice(0, limit)) {
        const link = document.createElement('a');
        link.href = href;
        link.textContent = label || symbol;
        const item = document.createElement('li');
        item.append(link);
        results.append(item);
      }
    })
    .catch(() => {
      message.textContent = '検索データを読み込めませんでした。';
    });
}
