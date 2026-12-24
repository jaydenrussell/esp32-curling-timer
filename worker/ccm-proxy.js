// Cloudflare Worker: reads the public CCM screen page server-side and returns it
// to the browser with CORS permission. The browser never talks to the club host,
// so the missing Access-Control-Allow-Origin header does not matter.
//
// Deploy: Cloudflare dashboard → Workers & Pages → Create → Worker → paste this
// file → deploy. Then set this in sheets-display.html:
//   var CCM_PROXY_URL = 'https://<worker-name>.workers.dev/?url=';
//
// The allowlist keeps it from becoming a general open proxy/SSRF endpoint.

const ALLOWED_HOSTS = new Set([
  'simcoecurlingclub.ca',
  'www.simcoecurlingclub.ca'
]);

export default {
  async fetch(request) {
    if (request.method === 'OPTIONS') {
      return new Response(null, {
        status: 204,
        headers: corsHeaders()
      });
    }

    const url = new URL(request.url);
    const target = url.searchParams.get('url');
    if (!target) return new Response('Missing ?url=', { status: 400 });

    let targetUrl;
    try {
      targetUrl = new URL(target);
    } catch (e) {
      return new Response('Invalid url', { status: 400 });
    }
    if (targetUrl.protocol !== 'https:' && targetUrl.protocol !== 'http:') {
      return new Response('Only http/https targets are allowed', { status: 400 });
    }
    if (!ALLOWED_HOSTS.has(targetUrl.hostname)) {
      return new Response('Host not allowed', { status: 403 });
    }

    let upstream;
    try {
      upstream = await fetch(targetUrl, {
        headers: {
          'user-agent': 'Mozilla/5.0 (compatible; curling-sheets-display)',
          'accept': 'text/html,application/xhtml+xml'
        },
        redirect: 'follow'
      });
    } catch (e) {
      return new Response('Upstream fetch failed: ' + e.message, { status: 502 });
    }

    const body = await upstream.text();
    return new Response(body, {
      status: upstream.status,
      headers: {
        'Content-Type': upstream.headers.get('content-type') || 'text/html; charset=utf-8',
        'Cache-Control': 'no-store',
        ...corsHeaders()
      }
    });
  }
};

function corsHeaders() {
  return {
    'Access-Control-Allow-Origin': '*',
    'Access-Control-Allow-Methods': 'GET, OPTIONS',
    'Access-Control-Allow-Headers': 'accept, accept-language, user-agent'
  };
}