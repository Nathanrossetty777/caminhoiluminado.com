<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Caminho Iluminado</title>
    <!-- Ícones gratuitos -->
    <link rel="stylesheet" href="https://cloudflare.com">
    <style>
        :root {
            --bg-principal: #0d1117;
            --card-bg: #161b22;
            --texto: #f0f6fc;
            --texto-secundario: #8b949e;
            --alerta: #ff4a4a;
            --alerta-hover: #cc3333;
            --cor-rota: #00ff88;
        }

        * {
            box-sizing: border-box;
            margin: 0;
            padding: 0;
            font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
        }

        body {
            background-color: var(--bg-principal);
            color: var(--texto);
            display: flex;
            flex-direction: column;
            min-height: 100vh;
            padding: 16px;
        }

        /* Topo do App */
        header {
            text-align: center;
            margin-bottom: 24px;
            padding-top: 10px;
        }

        header h1 {
            font-size: 24px;
            font-weight: 700;
            letter-spacing: -0.5px;
        }

        header h1 i {
            color: #ffd700;
            margin-right: 8px;
            text-shadow: 0 0 10px #ffd700;
        }

        header p {
            color: var(--texto-secundario);
            font-size: 14px;
            margin-top: 4px;
        }

        /* Status de Conexão */
        .status-badge {
            display: inline-flex;
            align-items: center;
            gap: 6px;
            background: #21262d;
            padding: 6px 12px;
            border-radius: 20px;
            font-size: 12px;
            margin-bottom: 20px;
            align-self: center;
        }
        .status-dot {
            width: 8px;
            height: 8px;
            border-radius: 50%;
            background: #238636;
        }
        .offline .status-dot {
            background: #da3633;
        }

        /* Seção Central - Botão de Pânico */
        .painel-central {
            flex: 1;
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            gap: 30px;
        }

        .botao-panico {
            width: 180px;
            height: 180px;
            border-radius: 50%;
            background: var(--alerta);
            border: 8px solid rgba(255, 74, 74, 0.2);
            color: white;
            font-size: 22px;
            font-weight: bold;
            cursor: pointer;
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            gap: 10px;
            box-shadow: 0 0 30px rgba(255, 74, 74, 0.4);
            transition: all 0.2s ease;
            -webkit-tap-highlight-color: transparent;
        }

        .botao-panico:active {
            transform: scale(0.95);
            background: var(--alerta-hover);
            box-shadow: 0 0 15px rgba(255, 74, 74, 0.6);
        }

        .botao-panico i {
            font-size: 40px;
        }

        /* Menu de Opções Rápidas */
        .opcoes-grid {
            width: 100%;
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 12px;
            margin-top: auto;
            margin-bottom: 20px;
        }

        .card-opcao {
            background: var(--card-bg);
            border: 1px solid #30363d;
            border-radius: 12px;
            padding: 16px;
            text-align: center;
            cursor: pointer;
            text-decoration: none;
            color: var(--texto);
            transition: background 0.2s;
        }

        .card-opcao:active {
            background: #21262d;
        }

        .card-opcao i {
            font-size: 24px;
            margin-bottom: 8px;
            display: block;
        }

        .card-opcao.mapa i { color: #58a6ff; }
        .card-opcao.audio i { color: #bc8cff; }

        /* Banner Informativo Offline */
        .info-offline {
            background: rgba(88, 166, 255, 0.1);
            border: 1px solid rgba(88, 166, 255, 0.2);
            padding: 12px;
            border-radius: 8px;
            font-size: 13px;
            text-align: center;
            color: #58a6ff;
            width: 100%;
        }
    </style>
</head>
<body>

    <!-- Topo -->
    <header>
        <h1><i class="fa-solid fa-lightbulb"></i>Caminho Iluminado</h1>
        <p>Rotas seguras e monitoradas pela comunidade</p>
    </header>

    <!-- Indicador Híbrido (Online/Offline) -->
    <div class="status-badge" id="statusBadge">
        <div class="status-dot"></div>
        <span id="statusTexto">Modo Online</span>
    </div>

    <!-- Painel Central -->
    <div class="painel-central">
        <!-- Botão de Emergência -->
        <button class="botao-panico" id="btnPanico" onclick="dispararAlerta()">
            <i class="fa-solid fa-triangle-exclamation"></i>
            <span>SOS</span>
        </button>

        <div class="info-offline">
            <i class="fa-solid fa-cloud-arrow-down"></i> Mapas do seu bairro salvos para uso sem internet.
        </div>
    </div>

    <!-- Navegação Rápida -->
    <div class="opcoes-grid">
        <a href="#" class="card-opcao mapa" onclick="alert('Próximo passo: Abrir o mapa offline')">
            <i class="fa-solid fa-map-location-dot"></i>
            <strong>Ver Rotas</strong>
        </a>
        <a href="#" class="card-opcao audio" onclick="alert('Próximo passo: Ativar comandos de voz')">
            <i class="fa-solid fa-headphones"></i>
            <strong>Áudio-Guia</strong>
        </a>
    </div>

    <!-- Lógica de Funcionamento -->
    <script>
        // Monitora se o celular está com ou sem internet em tempo real
        function atualizarStatusRede() {
            const badge = document.getElementById('statusBadge');
            const texto = document.getElementById('statusTexto');
            
            if (navigator.onLine) {
                badge.classList.remove('offline');
                texto.innerText = "Modo Online";
            } else {
                badge.classList.add('offline');
                texto.innerText = "Modo Offline (GPS Ativo)";
            }
        }

        window.addEventListener('online', atualizarStatusRede);
        window.addEventListener('offline', atualizarStatusRede);
        atualizarStatusRede(); // Executa ao abrir o app

        // Lógica do Botão de Pânico Híbrido
        function dispararAlerta() {
            if ("geolocation" in navigator) {
                navigator.geolocation.getCurrentPosition(function(position) {
                    const lat = position.coords.latitude;
                    const lon = position.coords.longitude;
                    
                    // Simulação de mensagem SMS (que funciona sem internet)
                    const mensagem = `ALERTA DE PERIGO! Preciso de ajuda no Caminho Iluminado. Minha localização: https://google.com{lat},${lon}`;
                    
                    alert(`🚨 ALERTA ENVIADO PARA A REDE LOCAL!\n\nSeu GPS foi capturado com sucesso.\n\nTexto enviado via SMS:\n"${mensagem}"`);
                }, function(error) {
                    alert("Aviso: Ative o GPS do seu celular para que a rede comunitária saiba onde você está.");
                });
            } else {
                alert("Alerta enviado para os comércios próximos via sinal padrão.");
            }
        }
    </script>
</body>
</html>
