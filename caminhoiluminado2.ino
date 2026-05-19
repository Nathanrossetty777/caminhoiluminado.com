<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Mapa - Caminho Iluminado</title>
    
    <!-- Leaflet CSS (Biblioteca de Mapas) -->
    <link rel="stylesheet" href="https://unpkg.com" />
    <!-- Ícones -->
    <link rel="stylesheet" href="https://cloudflare.com">
    
    <style>
        :root {
            --bg-principal: #0d1117;
            --card-bg: #161b22;
            --texto: #f0f6fc;
            --cor-rota: #00ff88;
            --cor-comercio: #ffd700;
        }

        * {
            box-sizing: border-box;
            margin: 0;
            padding: 0;
            font-family: -apple-system, sans-serif;
        }

        body {
            background-color: var(--bg-principal);
            color: var(--texto);
            display: flex;
            flex-direction: column;
            height: 100vh;
            overflow: hidden;
        }

        /* Barra de Topo */
        .topo-mapa {
            padding: 12px 16px;
            display: flex;
            align-items: center;
            justify-content: space-between;
            background: var(--card-bg);
            border-bottom: 1px solid #30363d;
            z-index: 1000;
        }

        .btn-voltar {
            color: var(--texto);
            text-decoration: none;
            font-size: 18px;
        }

        /* Container do Mapa */
        #map {
            flex: 1;
            width: 100%;
            z-index: 1;
        }

        /* Menu Inferior de Legendas/Ações */
        .painel-inferior {
            background: var(--card-bg);
            padding: 16px;
            border-top: 1px solid #30363d;
            z-index: 1000;
        }

        .legendas {
            display: flex;
            justify-content: space-around;
            font-size: 13px;
            margin-bottom: 12px;
        }

        .legenda-item {
            display: flex;
            align-items: center;
            gap: 6px;
        }

        .linha-rota {
            width: 20px;
            height: 4px;
            background: var(--cor-rota);
            border-radius: 2px;
        }

        .ponto-comercio {
            color: var(--cor-comercio);
        }

        .btn-localizacao {
            width: 100%;
            background: #238636;
            color: white;
            border: none;
            padding: 12px;
            border-radius: 8px;
            font-weight: bold;
            font-size: 15px;
            cursor: pointer;
            display: flex;
            align-items: center;
            justify-content: center;
            gap: 8px;
        }

        .btn-localizacao:active {
            background: #2ea043;
        }

        /* Estilização customizada dos popups do mapa */
        .leaflet-popup-content-wrapper {
            background: var(--card-bg) !important;
            color: var(--texto) !important;
            border: 1px solid #30363d;
        }
        .leaflet-popup-tip {
            background: var(--card-bg) !important;
        }
    </style>
</head>
<body>

    <!-- Barra de Topo -->
    <div class="topo-mapa">
        <a href="#" class="btn-voltar" onclick="alert('Voltando para tela inicial...')"><i class="fa-solid fa-arrow-left"></i></a>
        <h3>Rotas do Bairro</h3>
        <span style="font-size: 12px; color: #58a6ff;"><i class="fa-solid fa-database"></i> Salvo Offline</span>
    </div>

    <!-- O Mapa em si -->
    <div id="map"></div>

    <!-- Painel Inferior -->
    <div class="painel-inferior">
        <div class="legendas">
            <div class="legenda-item">
                <div class="linha-rota"></div>
                <span>Caminho Iluminado</span>
            </div>
            <div class="legenda-item">
                <i class="fa-solid fa-store ponto-comercio"></i>
                <span>Comércio Parceiro</span>
            </div>
        </div>
        
        <button class="btn-localizacao" onclick="centralizarNoUsuario()">
            <i class="fa-solid fa-location-crosshairs"></i> Minha Posição Atual
        </button>
    </div>

    <!-- Leaflet JS (Biblioteca de Mapas) -->
    <script src="https://unpkg.com"></script>
    
    <script>
        // Coordenadas iniciais simuladas (Exemplo: Centro de São Paulo)
        // Quando o projeto for para o seu bairro, você muda esses números para a latitude/longitude locais
        const centroBairro = [-23.55052, -46.633308]; 
        
        // 1. Inicializa o mapa
        const map = L.map('map', {
            zoomControl: false // Remove botões de +/- para focar no mobile
        }).setView(centroBairro, 16);

        // 2. Configura a camada do mapa (OpenStreetMap)
        // IMPORTANTE PARA OFFLINE: O navegador salva esses blocos (tiles) automaticamente no cache após o primeiro acesso com internet
        L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
            maxZoom: 19,
            attribution: '© OpenStreetMap'
        }).addTo(map);

        // 3. Simulação de uma Rota Segura (Caminho Iluminado)
        // Conjunto de pontos que formam a linha do trajeto da estação até o bairro
        const pontosDaRota = [
            [-23.55052, -46.633308], // Ponto inicial (Estação)
            [-23.55152, -46.632308], // Curva na rua X
            [-23.55252, -46.631308], // Meio do caminho
            [-23.55352, -46.631808]  // Ponto final residencial
        ];

        // Desenha a linha verde brilhante na rua
        const rotaSegura = L.polyline(pontosDaRota, {
            color: '#00ff88',
            weight: 6,
            opacity: 0.8
        }).addTo(map);

        // 4. Adiciona os Comércios Parceiros (Pontos de Apoio) no mapa
        const comercios = [
            { nome: "Padaria do Seu Manuel", coord: [-23.55152, -46.632308], descrição: "Aberta até às 23:30. Fachada iluminada." },
            { nome: "Drogaria São João", coord: [-23.55272, -46.631408], descrição: "Funcionamento 24h. Ponto de refúgio com botão de alerta." }
        ];

        // Ícone customizado para os comércios
        const iconeComercio = L.divIcon({
            html: '<i class="fa-solid fa-store" style="color: #ffd700; font-size: 20px; text-shadow: 0 0 5px #000;"></i>',
            className: 'custom-div-icon',
            iconSize: [20, 20],
            iconAnchor: [10, 10]
        });

        // Coloca os comércios no mapa
        comercios.forEach(loja => {
            L.marker(loja.coord, { icon: iconeComercio })
                .addTo(map)
                .bindPopup(`<strong>${loja.nome}</strong><br>${loja.descrição}`);
        });

        // 5. Função para rastrear a usuária pelo GPS do celular (Funciona Offline!)
        let marcadorUsuario = null;

        function centralizarNoUsuario() {
            if ("geolocation" in navigator) {
                navigator.geolocation.getCurrentPosition(function(position) {
                    const lat = position.coords.latitude;
                    const lon = position.coords.longitude;

                    // Se já tiver o marcador na tela, remove o antigo para atualizar
                    if (marcadorUsuario) { map.removeLayer(marcadorUsuario); }

                    // Cria o marcador azul da usuária
                    const iconeUsuario = L.divIcon({
                        html: '<i class="fa-solid fa-circle" style="color: #58a6ff; font-size: 16px; border: 3px solid white; border-radius: 50%; box-shadow: 0 0 10px rgba(0,0,0,0.5);"></i>',
                        className: 'user-icon',
                        iconSize: [16, 16]
                    });

                    marcadorUsuario = L.marker([lat, lon], { icon: iconeUsuario }).addTo(map);
                    map.setView([lat, lon], 17); // Dá zoom na posição dela
                    
                }, function() {
                    alert("Por favor, ative o GPS para se localizar no mapa.");
                });
            }
        }
    </script>
</body>
</html>
