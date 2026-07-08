using UnityEngine;
using UnityEngine.UI;

/// <summary>
/// Scroll horizontal contínuo de fundo usando UI RawImage.
/// Funciona com qualquer imagem (JPEG, PNG).
///
/// Setup:
/// 1. Na Hierarchy: UI → Raw Image
/// 2. No RawImage, arraste cenario1.jpeg no campo "Texture"
/// 3. Redimensione o RectTransform para cobrir a tela (Stretch/Stretch)
/// 4. Adicione este script no mesmo GameObject do RawImage
/// 5. Play!
/// </summary>
[RequireComponent(typeof(RawImage))]
public class InfiniteBackground : MonoBehaviour
{
    [Header("Configuração")]
    [Tooltip("Velocidade do scroll (positivo = move para a esquerda).")]
    [SerializeField] private float scrollSpeed = 0.2f;

    private RawImage _rawImage;
    private float _offset;

    private void Start()
    {
        _rawImage = GetComponent<RawImage>();

        if (_rawImage.texture == null)
        {
            Debug.LogError("[InfiniteBackground] Arraste uma textura (cenario1.jpeg) no campo Texture do RawImage.");
            enabled = false;
            return;
        }

        // Garante repetição
        _rawImage.texture.wrapMode = TextureWrapMode.Repeat;
    }

    private void Update()
    {
        _offset += scrollSpeed * Time.deltaTime;
        _rawImage.uvRect = new Rect(_offset, 0f, 1f, 1f);
    }
}
