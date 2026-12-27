<!-- Added by NightcapBrothers. -->
# NightcapBrothers

[Read in English](README.md)

O NightcapBrothers roda o Roblox no Linux. Ele é uma versão modificada do
[Nightcap](https://github.com/CoderDayton/nightcap), feito por CoderDayton e
colaboradores, que por sua vez vem do
[komaruworld/mocktail](https://github.com/komaruworld/mocktail). O crédito pelo
trabalho original é todo deles. A licença continua sendo a
[Apache 2.0](LICENSE).

**O NightcapBrothers não é oficial.** Ele não é feito, aprovado nem mantido pela
Roblox Corporation, e o Roblox não vem junto: ele é baixado quando você joga.

## O que ele tem

- Uma tela inicial roxa e verde, com os ajustes e o botão **Jogar**. Dá para
  escolher as duas cores.
- Inglês e português do Brasil.
- Um botão **Voltar ao padrão**, que não mexe no login, no idioma nem nas cores.
- Um botão **Reportar problema**. Ele mostra o texto antes e deixa de fora o login
  e os dados da conta.
- Três modos gráficos: **Batata** (o mais rápido), **Equilibrado** e **Bonito**
  (o mais lento). **Meus ajustes** volta como estava. O Roblox não deixa desligar
  as animações nem algumas partículas.
- Resolução a partir de 320x240, opção de ocupar a tela toda e qualidade das
  texturas.
- Um menu dentro do jogo, na tecla **F8**.
- FPS, ping, processador e memória na tela.

## Como pôr em português

1. Abra o NightcapBrothers.
2. Clique em **Appearance**, na esquerda.
3. Em **Language**, escolha **Português (Brasil)**.

## Como instalar

Ainda não há um instalador pronto. Por enquanto, é preciso montar o programa a
partir do código. O [README em inglês](README.md#building) mostra os programas
necessários. Depois:

```bash
git clone --recurse-submodules https://github.com/sosa83297/nightcapbrothers.git
cd nightcapbrothers
make build
make install PREFIX=$HOME/.local
```

As páginas de download citadas no README em inglês são do Nightcap original, não
do NightcapBrothers.
