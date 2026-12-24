// Vercel serverless function: /api/ccm-proxy?url=<encoded page URL>
// Framework-less Vercel function (api/ccm-proxy.mjs). It fetches the public CCM
// page server-side and returns it with CORS permission. Keep the allowlist narrow
// so this is not an open proxy/SSRF endpoint.
//
// If sheets-display.html is in this same Vercel project, set in that file:
//   var CCM_PROXY_URL = '/api/ccm-proxy?url=';
// If the display is on a different Vercel project/domain, use that deployment's
// absolute URL instead; the function returns Access-Control-Allow-Origin: *.

const ALLOWED_HOSTS = new Set([
  'simcoecurlingclub.ca',
  'www.simcoecurlingclub.ca'
]);

export default {
  async fetch(request) {
    const url = new URL(request.url);

    if (request.method === 'OPTIONS') {
      return new Response(null, { status: 204, headers: corsHeaders() });
    }

    if (request.method !== 'GET') {
      return json({ error: 'Method not allowed' }, 405);
    }

    const target = url.searchParams.get('url');
    if (!target) {
      return json({ error: 'Missing url' }, 400);
    }

    let targetUrl;
    try {
      targetUrl = new URL(target);
    } catch (e) {
      return json({ error: 'Invalid url' }, 400);
    }

    if (targetUrl.protocol !== 'https:') {
      return json({ error: 'Only https targets are allowed' }, 400);
    }
    if (!ALLOWED_HOSTS.has(targetUrl.hostname)) {
      return json({ error: 'Host not allowed' }, 403);
    }

    try {
      const upstream = await fetch(targetUrl, {
        headers: {
          'user-agent': 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0 Safari/537.36',
          'accept': 'text/html,application/xhtml+xml'
        },
        redirect: 'follow'
      });

      const body = await upstream.text();
      return new Response(body, {
        status: upstream.status,
        headers: {
          'Content-Type': upstream.headers.get('content-type') || 'text/html; charset=utf-8',
          'Cache-Control': 'no-store',
          ...corsHeaders()
        }
      });
    } catch (e) {
      console.error('ccm proxy error:', e && e.message);
      return json({ error: 'Upstream fetch failed', detail: e && e.message }, 502);
    }
  }
};

function corsHeaders() {
  return {
    'Access-Control-Allow-Origin': '*',
    'Access-Control-Allow-Methods': 'GET, OPTIONS',
    'Access-Control-Allow-Headers': 'accept, accept-language, user-agent'
  };
}

function json(obj, status) {
  return new Response(JSON.stringify(obj), {
    status,
    headers: {
      'Content-Type': 'application/json; charset=utf-8',
      ...corsHeaders()
    }
  });
}